/*
 * SPDX-FileCopyrightText: Copyright 2022 Arm Limited and/or its affiliates <open-source-office@arm.com>
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "DetectorPostProcessing.hpp"
#include "PlatformMath.hpp"
#include "console_output.h"
#include <cmath>
#include <map>


namespace arm {
namespace app {

// Constructor for the DetectorPostProcess class
DetectorPostProcess::DetectorPostProcess(
        TfLiteTensor* modelOutput0,	// Pointer to the first output tensor of the model
        TfLiteTensor* modelOutput1, // Pointer to the second output tensor of the model
        std::vector<object_detection::DetectionResult>& results,	// Reference to a vector to store detection results
        const object_detection::PostProcessParams& postProcessParams)	// Reference to post-processing parameters
        :   m_outputTensor0{modelOutput0},	// Initialize member variable with the first output tensor
            m_outputTensor1{modelOutput1},	// Initialize member variable with the second output tensor
            m_results{results},	// Initialize member variable with the results vector
            m_postProcessParams{postProcessParams}	// Initialize member variable with post-process parameters
{
    /* Init PostProcessing */
    this->m_net = object_detection::Network{
        .inputWidth  = postProcessParams.inputImgCols,	// Set input image width from post-process parameters
        .inputHeight = postProcessParams.inputImgRows,	// Set input image height from post-process parameters
        .numClasses  = postProcessParams.numClasses,	// Set number of classes from post-process parameters
        .branches =	// Initialize the branches
            {object_detection::Branch{ // First branch
									  .resolution  = postProcessParams.inputImgCols / 32,	// Calculate resolution
                                      .numBox      = 3,	// Number of boxes
                                      .anchor      = postProcessParams.anchor1,	// Anchor value for the first branch
                                      .modelOutput = this->m_outputTensor0->data.int8,	// Model output for the first tensor
                                      .scale       = (static_cast<TfLiteAffineQuantization*>(		// Scale value for the first tensor
                                                    this->m_outputTensor0->quantization.params))
                                                   ->scale->data[0],
                                      .zeroPoint = (static_cast<TfLiteAffineQuantization*>(	// Zero point value for the first tensor
                                                        this->m_outputTensor0->quantization.params))
                                                       ->zero_point->data[0],
                                      .size = this->m_outputTensor0->bytes},	// Size of the first tensor
             object_detection::Branch{	// Second branch
                                      .resolution  = postProcessParams.inputImgCols / 16,	// Calculate resolution
                                      .numBox      = 3,	// Number of boxes
                                      .anchor      = postProcessParams.anchor2,	// Anchor value for the second branch
                                      .modelOutput = this->m_outputTensor1->data.int8,	// Model output for the second tensor
                                      .scale       = (static_cast<TfLiteAffineQuantization*>(	// Scale value for the second tensor
                                                    this->m_outputTensor1->quantization.params))
                                                   ->scale->data[0],
                                      .zeroPoint = (static_cast<TfLiteAffineQuantization*>(	// Zero point value for the second tensor
                                                        this->m_outputTensor1->quantization.params))
                                                       ->zero_point->data[0],
                                      .size = this->m_outputTensor1->bytes}},	// Size of the second tensor
        .topN = postProcessParams.topN};	// Set the top N value from post-process parameters
    /* End init */
}
/*********************************************************************************************************************
 *  Performance NMS for multiple classes of detections, iteratively suppressing overlapping bounding boxes
 *  for each class based on their probabilities and the specified IoU threshold.
***********************************************************************************************************************/
static int count_track = -1;


static int global_track_id_counter = 0;
// The static map for stable detections from the *last* frame
static std::map<int, object_detection::DetectionResult> lastStableDetections;

// ASSUMING object_detection::DetectionResult has members m_x0 (top-left x), m_y0 (top-left y), m_w (width), m_h (height)
float calculateIoU(const object_detection::DetectionResult& a, const object_detection::DetectionResult& b)
{
    // Determine the coordinates of the intersection rectangle
    float xA = std::max(a.m_x0, b.m_x0);
    float yA = std::max(a.m_y0, b.m_y0);
    float xB = std::min(a.m_x0 + a.m_w, b.m_x0 + b.m_w);
    float yB = std::min(a.m_y0 + a.m_h, b.m_y0 + b.m_h);

    // Compute the area of intersection
    float interWidth = xB - xA;
    float interHeight = yB - yA;

    // Check for non-overlap
    if (interWidth <= 0 || interHeight <= 0) {
        return 0.0f;
    }

    float intersectionArea = interWidth * interHeight;

    // Compute the area of both the prediction and ground-truth rectangles
    float boxAArea = a.m_w * a.m_h;
    float boxBArea = b.m_w * b.m_h;

    // Compute the area of union (Area A + Area B - Intersection Area)
    float unionArea = boxAArea + boxBArea - intersectionArea;

    // IoU = Intersection Area / Union Area
    return intersectionArea / (unionArea + 1e-6f); // Add epsilon to prevent division by zero
}

// Add this structure definition near your existing object_detection structures
struct StabilizedDetection : public object_detection::DetectionResult {
    int m_age = 0; // Number of consecutive frames this track has been seen
};

bool DetectorPostProcess::DoPostProcess()
{
    /* Start postprocessing */
    int originalImageWidth  = m_postProcessParams.originalImageSize;
    int originalImageHeight = m_postProcessParams.originalImageSize;

    std::forward_list<image::Detection> detections;
    // Get new detections from the network
    GetNetworkBoxes(this->m_net, originalImageWidth, originalImageHeight, m_postProcessParams.threshold, detections);

    /* Do nms */
    CalculateNMS(detections, this->m_net.numClasses, this->m_postProcessParams.nms);

    // --- TRACKING/ASSOCIATION PARAMETERS (Adjust these for desired stability) ---
    const float ASSOCIATION_IOU_THRESHOLD = 0.7f; // IoU threshold to consider a match
    const float SMOOTHING_FACTOR = 0.9f;        // 0.0=no smoothing, 1.0=full smoothing
    const float CONFIDENCE_THRESHOLD = 0.7f;      // Minimum confidence to consider a new detection

    // Filter parameters (remain the same)
    float min_box_w = 0.25f * originalImageWidth;
    float min_box_h = 0.25f * originalImageHeight;
    float max_box_w = 0.9f * originalImageWidth;
    float max_box_h = 0.9f * originalImageHeight;

    // Temporary storage for the stable detections found in *this* frame
    std::map<int, object_detection::DetectionResult> currentStableDetections;

    // A list to hold the final *output* detections for this frame
    std::vector<object_detection::DetectionResult> currentFrameOutput;

    // --- Clear output from previous frame (important) ---
    this->m_results.clear();

    for (auto& it: detections) {
        // ... (Bounding box calculations and filtering remain the same) ...
        float xMin = it.bbox.x - it.bbox.w / 2.0f;
        float xMax = it.bbox.x + it.bbox.w / 2.0f;
        float yMin = it.bbox.y - it.bbox.h / 2.0f;
        float yMax = it.bbox.y + it.bbox.h / 2.0f;

        xMin = std::max(0.0f, xMin);
        yMin = std::max(0.0f, yMin);
        xMax = std::min((float)originalImageWidth, xMax);
        yMax = std::min((float)originalImageHeight, yMax);

        float boxWidth  = xMax - xMin;
        float boxHeight = yMax - yMin;

        float aspect = boxWidth / (boxHeight + 1e-6f);

        // ---- FILTERS ----
        if (boxWidth  < min_box_w || boxHeight < min_box_h) continue;
        if (boxWidth  > max_box_w || boxHeight > max_box_h) continue;
        if (aspect < 0.1f || aspect > 10.0f) continue;

        // pick class with max probability
        float max_prob = 0.0f;
        int max_class = -1;
        for (int j = 0; j < this->m_net.numClasses; ++j) {
            if (it.prob[j] > max_prob) {
                max_prob = it.prob[j];
                max_class = j;
            }
        }

        // Apply final confidence threshold
        if (max_class >= 0 && max_prob > CONFIDENCE_THRESHOLD) {
            object_detection::DetectionResult tmpResult = {};
            tmpResult.m_normalisedVal = max_prob;
            tmpResult.m_x0 = xMin;
            tmpResult.m_y0 = yMin;
            tmpResult.m_w  = boxWidth;
            tmpResult.m_h  = boxHeight;
            tmpResult.m_classid = max_class;

            // --- STABILIZATION LOGIC ---

            int best_match_id = -1;
            float max_iou = 0.0f;

            // 1. Try to associate with an existing stable detection
            for (const auto& pair : lastStableDetections) {
                // Check if the class matches to avoid tracking a wrong object
                if (pair.second.m_classid != tmpResult.m_classid) continue;

                float iou = calculateIoU(tmpResult, pair.second);

                if (iou > max_iou && iou > ASSOCIATION_IOU_THRESHOLD) {
                    max_iou = iou;
                    best_match_id = pair.first; // The ID is the key in the map
                }
            }

            int current_track_id;

            if (best_match_id != -1) {
                // MATCH FOUND: Apply temporal smoothing
                object_detection::DetectionResult& lastStable = lastStableDetections.at(best_match_id);
                current_track_id = best_match_id;

                // Linearly interpolate the new box position/size with the last stable one
                // new_value = old_value * (1 - alpha) + current_value * alpha
                float alpha = SMOOTHING_FACTOR;
                tmpResult.m_x0 = lastStable.m_x0 * (1.0f - alpha) + tmpResult.m_x0 * alpha;
                tmpResult.m_y0 = lastStable.m_y0 * (1.0f - alpha) + tmpResult.m_y0 * alpha;
                tmpResult.m_w  = lastStable.m_w  * (1.0f - alpha) + tmpResult.m_w  * alpha;
                tmpResult.m_h  = lastStable.m_h  * (1.0f - alpha) + tmpResult.m_h  * alpha;

                // The confidence can also be smoothed if desired, but often the current confidence is kept
                // tmpResult.m_normalisedVal = lastStable.m_normalisedVal * (1.0f - alpha) + tmpResult.m_normalisedVal * alpha;

            } else {
                // NO MATCH: This is a new object. Assign a unique ID.
                current_track_id = ++global_track_id_counter;
            }

            // Update the current stable list with the (potentially smoothed) result
            currentStableDetections[current_track_id] = tmpResult;

            // Add the stabilized result to the output list
            currentFrameOutput.push_back(tmpResult);
        }
    }

    // 2. Overwrite the last stable list with the current stable list for the next frame
    lastStableDetections = std::move(currentStableDetections);

    // 3. Update the member results list
    this->m_results = std::move(currentFrameOutput);

    return true;
}

//bool DetectorPostProcess::DoPostProcess()
//{
//    /* Start postprocessing */
//    int originalImageWidth  = m_postProcessParams.originalImageSize;
//    int originalImageHeight = m_postProcessParams.originalImageSize;
//
//    std::forward_list<image::Detection> detections;
//    GetNetworkBoxes(this->m_net, originalImageWidth, originalImageHeight, m_postProcessParams.threshold, detections);
//    static std::map<int, object_detection::DetectionResult> lastStableDetections;
//
//    count_track++;
//    /* Do nms */
//    CalculateNMS(detections, this->m_net.numClasses, this->m_postProcessParams.nms);
//
//
//    float min_box_w = 0.25f * originalImageWidth;   // minimum width: 2% of image width
//    float min_box_h = 0.25f * originalImageHeight;  // minimum height: 2% of image height
//    float max_box_w = 0.9f * originalImageWidth;    // max width
//    float max_box_h = 0.9f * originalImageHeight;
//
//    for (auto& it: detections) {
//    float xMin = it.bbox.x - it.bbox.w / 2.0f;
//    float xMax = it.bbox.x + it.bbox.w / 2.0f;
//    float yMin = it.bbox.y - it.bbox.h / 2.0f;
//    float yMax = it.bbox.y + it.bbox.h / 2.0f;
//
//    xMin = std::max(0.0f, xMin);
//    yMin = std::max(0.0f, yMin);
//    xMax = std::min((float)originalImageWidth, xMax);
//    yMax = std::min((float)originalImageHeight, yMax);
//
//    float boxWidth  = xMax - xMin;
//    float boxHeight = yMax - yMin;
//
//    float aspect = boxWidth / (boxHeight + 1e-6f); // avoid divide by zero
//
//
//    // pick class with max probability
//    float max_prob = 0.0f;
//    int max_class = -1;
//    for (int j = 0; j < this->m_net.numClasses; ++j) {
//        if (it.prob[j] > max_prob) {
//            max_prob = it.prob[j];
//            max_class = j;
//        }
//    }
//
//
//    // ---- FILTERS ----
//        if (boxWidth  < min_box_w || boxHeight < min_box_h) continue; // tiny boxes
//        if (boxWidth  > max_box_w || boxHeight > max_box_h) continue; // huge boxes
//        if (aspect < 0.1f || aspect > 10.0f) continue;                 // extreme aspect ratios
//
//
////    char msg[200];
////    snprintf(msg, sizeof(msg),
////             "\r\n######################################## BEFORE Results:TRACK COUNT: %d  x=%.2f y=%.2f w=%.2f h=%.2f class=%d confidence=%.3f ############################\r\n",
////             count_track, it.bbox.x, it.bbox.y, it.bbox.w, it.bbox.h, max_class, max_prob);
////    print_to_console(msg);
//
//     if (max_class >= 0 && max_prob > 0.7f) {
//         object_detection::DetectionResult tmpResult = {};
//         tmpResult.m_normalisedVal = max_prob;
//         tmpResult.m_x0 = xMin;
//         tmpResult.m_y0 = yMin;
//         tmpResult.m_w  = boxWidth;
//         tmpResult.m_h  = boxHeight;
//         tmpResult.m_classid = max_class;
////         char msg1[200];
////         snprintf(msg1, sizeof(msg1),
////                      "\r\n********************************** Results:TRACK COUNT: %d, x=%.2f y=%.2f w=%.2f h=%.2f class=%d confidence=%.3f *****************************\r\n",
////                      count_track,tmpResult.m_x0, tmpResult.m_y0, tmpResult.m_w, tmpResult.m_h, tmpResult.m_classid, tmpResult.m_normalisedVal);
////         print_to_console(msg1);
//
//         this->m_results.push_back(tmpResult);
//     }
//
////    char msg1[128];
////    snprintf(msg1, sizeof(msg1),
////             "AFTER NMS: x=%.2f y=%.2f w=%.2f h=%.2f class=%d confidence=%.3f\n",
////             it.bbox.x, it.bbox.y, it.bbox.w, it.bbox.h, max_class, max_prob);
////    print_to_console(msg1);
//}
//return true;
//}

//bool DetectorPostProcess::DoPostProcess()
//{
//    /* Start postprocessing */
//    int originalImageWidth  = m_postProcessParams.originalImageSize;
//    int originalImageHeight = m_postProcessParams.originalImageSize;
//
//    std::forward_list<image::Detection> detections;
//    // Get new detections from the network
//    GetNetworkBoxes(this->m_net, originalImageWidth, originalImageHeight, m_postProcessParams.threshold, detections);
//    // lastStableDetections is declared static, so it persists across calls
//    static std::map<int, object_detection::DetectionResult> lastStableDetections;
//
//    /* Do nms */
//    CalculateNMS(detections, this->m_net.numClasses, this->m_postProcessParams.nms);
//
//    float min_box_w = 0.25f * originalImageWidth;
//    float min_box_h = 0.25f * originalImageHeight;
//    float max_box_w = 0.9f * originalImageWidth;
//    float max_box_h = 0.9f * originalImageHeight;
//
//    // Temporary storage for the stable detections found in *this* frame
//    std::map<int, object_detection::DetectionResult> currentStableDetections;
//
//    // A list to hold the final *output* detections for this frame
//    std::vector<object_detection::DetectionResult> currentFrameOutput;
//
//    // --- TRACKING/ASSOCIATION PARAMETERS (Adjust these for desired stability) ---
//    // IoU threshold to consider a new detection a match for a stable one
//    const float ASSOCIATION_IOU_THRESHOLD = 0.6f;
//    // Factor for temporal smoothing: 0.0=no smoothing (blinky), 1.0=full smoothing (stuck)
//    const float SMOOTHING_FACTOR = 0.5f;
//
//    // Helper function (needs to be defined outside or as a lambda/static member)
//    // float calculateIoU(const object_detection::DetectionResult& a, const object_detection::DetectionResult& b);
//
//
//    for (auto& it: detections) {
//        // ... (Bounding box calculations and filtering remain the same) ...
//        float xMin = it.bbox.x - it.bbox.w / 2.0f;
//        float xMax = it.bbox.x + it.bbox.w / 2.0f;
//        float yMin = it.bbox.y - it.bbox.h / 2.0f;
//        float yMax = it.bbox.y + it.bbox.h / 2.0f;
//
//        xMin = std::max(0.0f, xMin);
//        yMin = std::max(0.0f, yMin);
//        xMax = std::min((float)originalImageWidth, xMax);
//        yMax = std::min((float)originalImageHeight, yMax);
//
//        float boxWidth  = xMax - xMin;
//        float boxHeight = yMax - yMin;
//
//        float aspect = boxWidth / (boxHeight + 1e-6f);
//
//        // ---- FILTERS ----
//        if (boxWidth  < min_box_w || boxHeight < min_box_h) continue;
//        if (boxWidth  > max_box_w || boxHeight > max_box_h) continue;
//        if (aspect < 0.1f || aspect > 10.0f) continue;
//
//        // pick class with max probability
//        float max_prob = 0.0f;
//        int max_class = -1;
//        for (int j = 0; j < this->m_net.numClasses; ++j) {
//            if (it.prob[j] > max_prob) {
//                max_prob = it.prob[j];
//                max_class = j;
//            }
//        }
//
//        // Apply final confidence threshold
//        if (max_class >= 0 && max_prob > 0.7f) {
//            object_detection::DetectionResult tmpResult = {};
//            tmpResult.m_normalisedVal = max_prob;
//            tmpResult.m_x0 = xMin;
//            tmpResult.m_y0 = yMin;
//            tmpResult.m_w  = boxWidth;
//            tmpResult.m_h  = boxHeight;
//            tmpResult.m_classid = max_class;
//
//
//            // --- STABILIZATION LOGIC ---
//
//            // 1. Try to associate with an existing stable detection
//            int best_match_id = -1;
//            float max_iou = 0.0f;
//
//            for (const auto& pair : lastStableDetections) {
//                // Check if the class matches to avoid tracking a wrong object
//                if (pair.second.m_classid != tmpResult.m_classid) continue;
//
//                // ASSUME calculateIoU is available: calculates IoU between two DetectionResult structs
//                float iou = calculateIoU(tmpResult, pair.second);
//
//                if (iou > max_iou && iou > ASSOCIATION_IOU_THRESHOLD) {
//                    max_iou = iou;
//                    best_match_id = pair.first; // The ID is the key in the map
//                }
//            }
//
//
//            if (best_match_id != -1) {
//                // MATCH FOUND: Apply temporal smoothing and update the ID
//                object_detection::DetectionResult& lastStable = lastStableDetections.at(best_match_id);
//
//                // Linearly interpolate the new box position/size with the last stable one
//                // new_value = old_value * (1 - alpha) + current_value * alpha
//                tmpResult.m_x0 = lastStable.m_x0 * (1.0f - SMOOTHING_FACTOR) + tmpResult.m_x0 * SMOOTHING_FACTOR;
//                tmpResult.m_y0 = lastStable.m_y0 * (1.0f - SMOOTHING_FACTOR) + tmpResult.m_y0 * SMOOTHING_FACTOR;
//                tmpResult.m_w  = lastStable.m_w  * (1.0f - SMOOTHING_FACTOR) + tmpResult.m_w  * SMOOTHING_FACTOR;
//                tmpResult.m_h  = lastStable.m_h  * (1.0f - SMOOTHING_FACTOR) + tmpResult.m_h  * SMOOTHING_FACTOR;
//
//                // Use the same ID for tracking
//                // You would need an ID assignment mechanism, let's assume `best_match_id` is the stable ID
//                // ... (If your DetectionResult has an ID, set it here) ...
//
//                // Update the current stable list with the smoothed result
//                currentStableDetections[best_match_id] = tmpResult;
//
//            } else {
//                // NO MATCH: This is a new detection.
//                // Assign a new, unique ID (This requires a global/persistent ID counter)
//                // For simplicity, let's just add it as a new stable detection.
//                // NOTE: A proper implementation needs an ID assignment system.
//                // For this example, let's just use a temporary ID counter
//                static int new_id_counter = 0;
//                currentStableDetections[++new_id_counter] = tmpResult;
//            }
//
//            // Add the (potentially smoothed) result to the output list
//            currentFrameOutput.push_back(tmpResult);
//        }
//    }
//
//    // 2. Overwrite the last stable list with the current stable list
//    lastStableDetections = std::move(currentStableDetections);
//
//    // 3. Update the member results list
//    this->m_results = std::move(currentFrameOutput);
//
//    return true;
//}

// NOTE: You MUST implement an IoU function for this to work
// float calculateIoU(const object_detection::DetectionResult& a, const object_detection::DetectionResult& b) { ... }



/*********************************************************************************************************************
* Insert new detections while maintaining the top N detections based on confidence scores with the top of the list having the largest objectness score
* @param[IN]   std::forward_list<image::Detection>& detections: the neural network output
* @param[IN]   image::Detection& det: A reference to the new detection that needs to be inserted into the list
***********************************************************************************************************************/
void DetectorPostProcess::InsertTopNDetections(std::forward_list<image::Detection>& detections, image::Detection& det)
{
    std::forward_list<image::Detection>::iterator it;
    std::forward_list<image::Detection>::iterator last_it;
    for ( it = detections.begin(); it != detections.end(); ++it ) {
        if(it->objectness > det.objectness)
            break;
        last_it = it;
    }
    if(it != detections.begin()) {
        detections.emplace_after(last_it, det);
        detections.pop_front();
    }
}

/*********************************************************************************************************************
 *  This function processes the output of an object detection neural network, generates bounding box predictions,
 *  calculates the scores and class probabilities, and retains the top N detections based on confidence scores.
 *  @param[IN]   object_detection::Network& net: the neural network output
 *  @param[IN]   int imageWidth: width of the input image.
 *  @param[IN]   int imageHeight: height of the input image.
 *  @param[IN]   float threshold: the confidence threshold. Bounding boxes with confidence scores below this threshold will be discarded.
 *  @param[IN]   std::forward_list<image::Detection>& detections: A forward list of image::Detection objects.
 *  			 This list will be populated with the detected objects.
***********************************************************************************************************************/
const float anchor1[] = {28, 62, 37, 116, 79, 63};
const float anchor2[] = {46, 174, 159, 60, 131, 161};

void DetectorPostProcess::GetNetworkBoxes(
        object_detection::Network& net,
        int imageWidth,
        int imageHeight,
        float threshold,
        std::forward_list<image::Detection>& detections)
{
    int numClasses = net.numClasses;
    int num = 0;
    auto det_objectness_comparator = [](image::Detection& pa, image::Detection& pb) {
        return pa.objectness < pb.objectness;
    };

    // --- UPDATED: Network Input Size is 192x192, used for anchor normalization ---
    const float netInputWidth = 192.0f;
    const float netInputHeight = 192.0f;
    // Safety minimum dimension to prevent numerical instability or zero-sized boxes
    const float MIN_DIM_NORMALIZED = 0.01f; // Represents 1.92 pixels on a 192x192 input

    for (size_t i = 0; i < net.branches.size(); ++i) {
        int gridSize = net.branches[i].resolution;
        int channel = net.branches[i].numBox * (5 + numClasses);

        for (int y = 0; y < gridSize; y++) {
            for (int x = 0; x < gridSize; x++) {
                for (int anc = 0; anc < net.branches[i].numBox; anc++) {

                    int bbox_obj_offset = y * gridSize * channel + x * channel + anc * (5 + numClasses) + 4;
                    float objectness = math::MathUtils::SigmoidF32(
                        (static_cast<float>(net.branches[i].modelOutput[bbox_obj_offset]) - (float)net.branches[i].zeroPoint) 
                        * net.branches[i].scale
                    );

                    if (objectness > threshold) {
                        image::Detection det;
                        det.objectness = objectness;

                        int bbox_x_offset = bbox_obj_offset - 4;
                        int bbox_y_offset = bbox_x_offset + 1;
                        int bbox_w_offset = bbox_x_offset + 2;
                        int bbox_h_offset = bbox_x_offset + 3;
                        int bbox_scores_offset = bbox_x_offset + 5;

                        // --- 1. Extract raw predictions (tx, ty, tw, th) ---
                        float tx = (static_cast<float>(net.branches[i].modelOutput[bbox_x_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
                        float ty = (static_cast<float>(net.branches[i].modelOutput[bbox_y_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
                        float tw = (static_cast<float>(net.branches[i].modelOutput[bbox_w_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
                        float th = (static_cast<float>(net.branches[i].modelOutput[bbox_h_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;

                        // --- 2. Sigmoid center coordinates (Normalized 0-1) ---
                        float bx = (math::MathUtils::SigmoidF32(tx) + x) / gridSize;
                        float by = (math::MathUtils::SigmoidF32(ty) + y) / gridSize;

                        // --- 3. Clip tw/th ---
                        tw = std::max(-4.0f, std::min(tw, 4.0f));
                        th = std::max(-4.0f, std::min(th, 4.0f));

                        // --- 4. Width/height using normalized anchors (FIX APPLIED) ---
                        // float anchor_w_pixel = net.branches[i].anchor[anc * 2]; 
                        // float anchor_h_pixel = net.branches[i].anchor[anc * 2 + 1];

                        float anchor_w_pixel, anchor_h_pixel;

                        // Match anchors to each detection head based on grid resolution
                        if (gridSize == 12) {
                            // Large grid -> anchor1
                            anchor_w_pixel = anchor1[anc * 2];
                            anchor_h_pixel = anchor1[anc * 2 + 1];
                        } else if (gridSize == 6) {
                            // Small grid -> anchor2
                            anchor_w_pixel = anchor2[anc * 2];
                            anchor_h_pixel = anchor2[anc * 2 + 1];
                        } else {
                            // Default fallback
                            anchor_w_pixel = net.branches[i].anchor[anc * 2];
                            anchor_h_pixel = net.branches[i].anchor[anc * 2 + 1];
                        }
                        
                        // FIX: Normalize the anchor by the network's input size (192)
                        float anchor_w_normalized = anchor_w_pixel / netInputWidth; 
                        float anchor_h_normalized = anchor_h_pixel / netInputHeight;

                        // --- Predict width/height (stabilized exponential growth) ---
                        float bw_pred = anchor_w_normalized * std::expf(std::min(tw, 2.0f));
                        float bh_pred = anchor_h_normalized * std::expf(std::min(th, 2.0f));

                        // --- Clamp to prevent excessive box expansion ---
//                        float bw = std::max(MIN_DIM_NORMALIZED, std::min(bw_pred, 0.5f));
//                        float bh = std::max(MIN_DIM_NORMALIZED, std::min(bh_pred, 0.5f));


                        // // Calculate predicted normalized width/height
//                         float bw_pred = anchor_w_normalized * std::exp(tw);
//                         float bh_pred = anchor_h_normalized * std::exp(th);

                        // // Clamp width/height to prevent extremely small or excessively large boxes (max 0.9)
                         float bw = std::max(MIN_DIM_NORMALIZED, std::min(bw_pred, 0.9f));
                         float bh = std::max(MIN_DIM_NORMALIZED, std::min(bh_pred, 0.9f));

                        char msg[128];
                        snprintf(msg, sizeof(msg),"Detection %d:bx=%.2f, by=%.2f, bw=%.2f, bh=%.2f\n",bx,by,bw,bh);
                        //print_to_console(msg);

                        // --- 5. Convert to pixel coordinates (using output image size) ---
                        det.bbox.x = bx * imageWidth;
                        det.bbox.y = by * imageHeight;
                        det.bbox.w = bw * imageWidth;
                        det.bbox.h = bh * imageHeight;

                        // --- 6. Convert from center to top-left corner ---
                        float xMin = det.bbox.x - det.bbox.w / 2.0f;
                        float yMin = det.bbox.y - det.bbox.h / 2.0f;

                        // --- 7. Clip to image boundaries ---
                        xMin = std::max(0.0f, std::min(xMin, (float)imageWidth));
                        yMin = std::max(0.0f, std::min(yMin, (float)imageHeight));
                        det.bbox.w = std::min(det.bbox.w, (float)(imageWidth - xMin));
                        det.bbox.h = std::min(det.bbox.h, (float)(imageHeight - yMin));
                        det.bbox.x = xMin;
                        det.bbox.y = yMin;

                        if (det.bbox.w <= 0 || det.bbox.h <= 0) continue;

                        // --- 8. Class probabilities ---
                        det.prob.clear();
                        float max_prob = 0.0f;
                        for (int c = 0; c < numClasses; c++) {
                            float cls_sig = math::MathUtils::SigmoidF32(
                                (static_cast<float>(net.branches[i].modelOutput[bbox_scores_offset + c]) - net.branches[i].zeroPoint)
                                * net.branches[i].scale
                            );
                            cls_sig *= objectness;  // multiply by objectness
                            det.prob.push_back(cls_sig);
                            if (cls_sig > max_prob) max_prob = cls_sig;
                        }

                        // --- 9. Insert into top-N detections ---
                        if (num < net.topN || net.topN <= 0) {
                            detections.emplace_front(det);
                            num++;
                        } else if (num == net.topN) {
                            detections.sort(det_objectness_comparator);
                            InsertTopNDetections(detections, det);
                            num++;
                        } else {
                            InsertTopNDetections(detections, det);
                        }
                    }
                }
            }
        }
    }
    if (num > net.topN) num--;
}

}
}
// void DetectorPostProcess::GetNetworkBoxes(
//         object_detection::Network& net,
//         int imageWidth,
//         int imageHeight,
//         float threshold,
//         std::forward_list<image::Detection>& detections)
// {
//     int numClasses = net.numClasses;
//     int num = 0;
//     auto det_objectness_comparator = [](image::Detection& pa, image::Detection& pb) {
//         return pa.objectness < pb.objectness;
//     };

//     for (size_t i = 0; i < net.branches.size(); ++i) {
//         int gridSize = net.branches[i].resolution;
//         int channel = net.branches[i].numBox * (5 + numClasses);

//         for (int y = 0; y < gridSize; y++) {
//             for (int x = 0; x < gridSize; x++) {
//                 for (int anc = 0; anc < net.branches[i].numBox; anc++) {

//                     int bbox_obj_offset = y * gridSize * channel + x * channel + anc * (5 + numClasses) + 4;
//                     float objectness = math::MathUtils::SigmoidF32(
//                         (static_cast<float>(net.branches[i].modelOutput[bbox_obj_offset]) - (float)net.branches[i].zeroPoint) 
//                         * net.branches[i].scale
//                     );

//                     if (objectness > threshold) {
//                         image::Detection det;
//                         det.objectness = objectness;

//                         int bbox_x_offset = bbox_obj_offset - 4;
//                         int bbox_y_offset = bbox_x_offset + 1;
//                         int bbox_w_offset = bbox_x_offset + 2;
//                         int bbox_h_offset = bbox_x_offset + 3;
//                         int bbox_scores_offset = bbox_x_offset + 5;

//                         // --- 1. Extract raw predictions ---
//                         float tx = (static_cast<float>(net.branches[i].modelOutput[bbox_x_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
//                         float ty = (static_cast<float>(net.branches[i].modelOutput[bbox_y_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
//                         float tw = (static_cast<float>(net.branches[i].modelOutput[bbox_w_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;
//                         float th = (static_cast<float>(net.branches[i].modelOutput[bbox_h_offset]) - net.branches[i].zeroPoint) * net.branches[i].scale;

//                         // --- 2. Sigmoid center coordinates ---
//                         float bx = (math::MathUtils::SigmoidF32(tx) + x) / gridSize;
//                         float by = (math::MathUtils::SigmoidF32(ty) + y) / gridSize;

//                         // --- 3. Clip tw/th ---
//                         tw = std::max(-4.0f, std::min(tw, 4.0f));
//                         th = std::max(-4.0f, std::min(th, 4.0f));

//                         // --- 4. Width/height using normalized anchors ---
//                         float anchor_w = net.branches[i].anchor[anc * 2];   // normalized 0-1
//                         float anchor_h = net.branches[i].anchor[anc * 2 + 1]; // normalized 0-1
//                         float bw = std::min(anchor_w * std::exp(tw), 0.9f);  // normalized max 0.9
//                         float bh = std::min(anchor_h * std::exp(th), 0.9f);  // normalized max 0.9

//                         // --- 5. Convert to pixel coordinates ---
//                         det.bbox.x = bx * imageWidth;
//                         det.bbox.y = by * imageHeight;
//                         det.bbox.w = bw * imageWidth;
//                         det.bbox.h = bh * imageHeight;

//                         // --- 6. Convert from center to top-left corner ---
//                         float xMin = det.bbox.x - det.bbox.w / 2.0f;
//                         float yMin = det.bbox.y - det.bbox.h / 2.0f;

//                         // --- 7. Clip to image boundaries ---
//                         xMin = std::max(0.0f, std::min(xMin, (float)imageWidth));
//                         yMin = std::max(0.0f, std::min(yMin, (float)imageHeight));
//                         det.bbox.w = std::min(det.bbox.w, (float)(imageWidth - xMin));
//                         det.bbox.h = std::min(det.bbox.h, (float)(imageHeight - yMin));
//                         det.bbox.x = xMin;
//                         det.bbox.y = yMin;

//                         if (det.bbox.w <= 0 || det.bbox.h <= 0) continue;

//                         // --- 8. Class probabilities ---
//                         det.prob.clear();
//                         float max_prob = 0.0f;
//                         for (int c = 0; c < numClasses; c++) {
//                             float cls_sig = math::MathUtils::SigmoidF32(
//                                 (static_cast<float>(net.branches[i].modelOutput[bbox_scores_offset + c]) - net.branches[i].zeroPoint)
//                                 * net.branches[i].scale
//                             );
//                             cls_sig *= objectness;  // multiply by objectness
//                             det.prob.push_back(cls_sig);
//                             if (cls_sig > max_prob) max_prob = cls_sig;
//                         }

//                         // --- 9. Insert into top-N detections ---
//                         if (num < net.topN || net.topN <= 0) {
//                             detections.emplace_front(det);
//                             num++;
//                         } else if (num == net.topN) {
//                             detections.sort(det_objectness_comparator);
//                             InsertTopNDetections(detections, det);
//                             num++;
//                         } else {
//                             InsertTopNDetections(detections, det);
//                         }
//                     }
//                 }
//             }
//         }
//     }
//     if (num > net.topN) num--;
// }

// }}


// void DetectorPostProcess::GetNetworkBoxes(
//         object_detection::Network& net,
//         int imageWidth,
//         int imageHeight,
//         float threshold,
//         std::forward_list<image::Detection>& detections)
// {
//     int numClasses = net.numClasses;
//     int num = 0;
//     auto det_objectness_comparator = [](image::Detection& pa, image::Detection& pb) {
//         return pa.objectness < pb.objectness;
//     };
//     for (size_t i = 0; i < net.branches.size(); ++i) {
//         int height   = net.branches[i].resolution;
//         int width    = net.branches[i].resolution;
//         int channel  = net.branches[i].numBox*(5+numClasses);

//         for (int h = 0; h < net.branches[i].resolution; h++) {
//             for (int w = 0; w < net.branches[i].resolution; w++) {
//                 for (int anc = 0; anc < net.branches[i].numBox; anc++) {

//                     /* Objectness score */
//                     int bbox_obj_offset = h * width * channel + w * channel + anc * (numClasses + 5) + 4;
//                     float objectness = math::MathUtils::SigmoidF32(
//                             (static_cast<float>(net.branches[i].modelOutput[bbox_obj_offset])
//                             - (float)net.branches[i].zeroPoint
//                             ) * net.branches[i].scale);

//                     if(objectness > threshold) {
//                         image::Detection det;
//                         det.objectness = objectness;
//                         /* Get bbox prediction data for each anchor, each feature point */
//                         int bbox_x_offset = bbox_obj_offset -4;
//                         int bbox_y_offset = bbox_x_offset + 1;
//                         int bbox_w_offset = bbox_x_offset + 2;
//                         int bbox_h_offset = bbox_x_offset + 3;
//                         int bbox_scores_offset = bbox_x_offset + 5;

//                         det.bbox.x = (static_cast<float>(net.branches[i].modelOutput[bbox_x_offset])
//                                 - (float)net.branches[i].zeroPoint) * net.branches[i].scale;
//                         det.bbox.y = (static_cast<float>(net.branches[i].modelOutput[bbox_y_offset])
//                                 - (float)net.branches[i].zeroPoint) * net.branches[i].scale;
//                         det.bbox.w = (static_cast<float>(net.branches[i].modelOutput[bbox_w_offset])
//                                 - (float)net.branches[i].zeroPoint) * net.branches[i].scale;
//                         det.bbox.h = (static_cast<float>(net.branches[i].modelOutput[bbox_h_offset])
//                                 - (float)net.branches[i].zeroPoint) * net.branches[i].scale;

//                         float bbox_x, bbox_y;

//                         /* Eliminate grid sensitivity trick involved in YOLOv4 */
//                         bbox_x = math::MathUtils::SigmoidF32(det.bbox.x);
//                         bbox_y = math::MathUtils::SigmoidF32(det.bbox.y);
//                         det.bbox.x = (float)((bbox_x + (float)w) / (float)(width));
//                         det.bbox.y = (float)((bbox_y + (float)h) / (float)(height));

//                         // det.bbox.w = (float)(std::exp(det.bbox.w) * net.branches[i].anchor[anc*2] / net.inputWidth);
//                         // det.bbox.h = (float)(std::exp(det.bbox.h) * net.branches[i].anchor[anc*2+1] / net.inputHeight);
                        

//                         det.bbox.w = (float)(std::exp(det.bbox.w) * net.branches[i].anchor[anc*2] / (float)(width));
//                         det.bbox.h = (float)(std::exp(det.bbox.h) * net.branches[i].anchor[anc*2+1] / (float)(height));


//                         for (int s = 0; s < numClasses; s++) {
//                             float sig = math::MathUtils::SigmoidF32(
//                                     (static_cast<float>(net.branches[i].modelOutput[bbox_scores_offset + s]) -
//                                     (float)net.branches[i].zeroPoint) * net.branches[i].scale
//                                     ) * objectness;
//                             det.prob.emplace_back((sig > threshold) ? sig : 0);
//                         }

//                         /* Correct_YOLO_boxes */
//                         // det.bbox.x *= imageWidth;
//                         // det.bbox.w *= imageWidth;
//                         // det.bbox.y *= imageHeight;
//                         // det.bbox.h *= imageHeight;


//                         float xMin = det.bbox.x * imageWidth - det.bbox.w * imageWidth / 2.0f;
//                         float yMin = det.bbox.y * imageHeight - det.bbox.h * imageHeight / 2.0f;
//                         float xMax = det.bbox.x * imageWidth + det.bbox.w * imageWidth / 2.0f;
//                         float yMax = det.bbox.y * imageHeight + det.bbox.h * imageHeight / 2.0f;

//                         xMin = std::max(0.0f, std::min(xMin, (float)imageWidth));
//                         yMin = std::max(0.0f, std::min(yMin, (float)imageHeight));
//                         xMax = std::max(0.0f, std::min(xMax, (float)imageWidth));
//                         yMax = std::max(0.0f, std::min(yMax, (float)imageHeight));

//                         det.bbox.x = xMin;
//                         det.bbox.y = yMin;
//                         det.bbox.w = xMax - xMin;
//                         det.bbox.h = yMax - yMin;
                        
//                         if(det.bbox.w <= 0 || det.bbox.h <= 0) continue;

//                         if (num < net.topN || net.topN <=0) {
//                             detections.emplace_front(det);
//                             num += 1;
//                         } else if (num == net.topN) {
//                             detections.sort(det_objectness_comparator);
//                             InsertTopNDetections(detections, det);
//                             num += 1;
//                         } else {
//                             InsertTopNDetections(detections, det);
//                         }
//                     }
//                 }
//             }
//         }
//     }
//     if(num > net.topN)
//         num -=1;
// }

// } /* namespace app */
// } /* namespace arm */
