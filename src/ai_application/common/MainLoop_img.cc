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
#include "Classifier.hpp"
#include "ImgClassProcessing.hpp"
#include "log_macros.h"
#include "common_util.h"
#include "Labels.h"
#include "display_layer.h"
#include "console_output.h"
#include "stdio.h"

extern "C" {
#include "time_counter.h"
#include "wrapper.h"

float application_pitch_score = 0.0f;
int   application_pitch_class = -1;
float application_yaw_score   = 0.0f;
int   application_yaw_class   = -1;

// Global variables for pitch/yaw angles
float pitch_angle = 0.0f;
float yaw_angle   = 0.0f;

extern float g_pitch_rad;
extern float g_yaw_rad;

void update_classification_result(unsigned index, unsigned short category, float probability);
}

#define IMAGE_DATA_SIZE  (AI_INPUT_IMAGE_WIDTH_GAZE * AI_INPUT_IMAGE_HEIGHT_GAZE * AI_INPUT_IMAGE_BYTE_PER_PIXEL_GAZE) //@@
extern int8_t model_buffer_int8[IMAGE_DATA_SIZE];

int CompareOutput(const uint8_t* reference, const uint8_t* actual_output, const uint64_t size_in_elements, const float epsilon) {
    int mismatches = 0;
    for (uint32_t i = 0; i < size_in_elements; i += 1) {
        float diff = (actual_output[i] - reference[i]);
        if (diff > epsilon) {
            mismatches += 1;
        }
    }
    return mismatches;
}


void create_int8_tensor(TfLiteTensor* tensor, int8_t* input_ptr, float scale, int zero_point) {
    // Set type to int8
    tensor->type = kTfLiteInt8;

    // Assign the existing input pointer
    tensor->data.int8 = input_ptr;

    // Set bytes
    tensor->bytes = 1000;

    // Set dims to NULL as requested
    tensor->dims = NULL;
    // Allocate and set quantization parameters on the stack
    static TfLiteAffineQuantization quantization;  // Static to avoid malloc
    static TfLiteFloatArray scale_array;           // Static to avoid malloc
    static TfLiteIntArray zero_point_array;       // Static to avoid malloc

    // Set scale
    scale_array.size = 1;
    scale_array.data[0] = scale;
    quantization.scale = &scale_array;

    // Set zero point
    zero_point_array.size = 1;
    zero_point_array.data[0] = zero_point;
    quantization.zero_point = &zero_point_array;

    quantization.quantized_dimension = 0;  // Per-tensor quantization

    tensor->quantization.type = kTfLiteAffineQuantization;
    tensor->quantization.params = &quantization;

    // Set allocation type
    tensor->allocation_type = kTfLiteArenaRw;

    // Set other fields
    tensor->is_variable = false;
}

static bool PresentInferenceResult(const std::vector<arm::app::ClassificationResult> &results)
{
    const char** labels = getLabelPtr();
    for (uint32_t i = 0; i < results.size(); ++i) {
        update_classification_result((unsigned)i, (unsigned short)results[i].m_labelIdx, (float)results[i].m_normalisedVal);
    }

    return true;
}

void copy_data_to_mera(int8_t* ptr, uint8_t* src, uint32_t size) {
    for(uint32_t i = 0; i < size; i++){
        ptr[i] = src[i] - 128;
    }
}

bool main_loop_image_classification()
{
    // Copy input
    copy_data_to_mera((int8_t*)mera_input_ptr(),
                      (uint8_t*)model_buffer_int8,
                      (uint32_t)IMAGE_DATA_SIZE);

    // Run inference
    uint32_t old_counter = TimeCounter_CurrentCountGet();
    mera_invoke();
    uint32_t new_counter = TimeCounter_CurrentCountGet();
    application_processing_time.ai_inference_time_ms =
        TimeCounter_CountValueConvertToMs(old_counter, new_counter);

    // === Fetch outputs (raw float pointers) ===
    float* pitch_output =GetModelOutputPtr_StatefulPartitionedCall_0_70025();
    float* yaw_output   = GetModelOutputPtr_StatefulPartitionedCall_1_70027();

    if (!pitch_output || !yaw_output) {
        error("Failed to get model outputs.");
        return false;
    }

    // === Find top class for Pitch ===
    int top_pitch_idx = 0;
    float top_pitch_val = pitch_output[0];
    for (int i = 1; i < NUM_BINS; i++) {
        if (pitch_output[i] > top_pitch_val) {
            top_pitch_val = pitch_output[i];
            top_pitch_idx = i;
        }
    }
    application_pitch_class = top_pitch_idx;
    application_pitch_score = top_pitch_val;

    // === Find top class for Yaw ===
    int top_yaw_idx = 0;
    float top_yaw_val = yaw_output[0];
    for (int i = 1; i < NUM_BINS; i++) {
        if (yaw_output[i] > top_yaw_val) {
            top_yaw_val = yaw_output[i];
            top_yaw_idx = i;
        }
    }
    application_yaw_class = top_yaw_idx;
    application_yaw_score = top_yaw_val;

    pitch_angle = (top_pitch_idx + 0.5f) * BIN_WIDTH - (ANGLE_RANGE / 2.0f);

    yaw_angle = (top_yaw_idx + 0.5f) * BIN_WIDTH - (ANGLE_RANGE / 2.0f);

    // --- Update globals for display ---
    g_pitch_rad = pitch_angle;
    g_yaw_rad   = yaw_angle;

    // === Update results if your app still expects them ===
    update_classification_result(0, (unsigned short)top_pitch_idx, top_pitch_val);
    update_classification_result(1, (unsigned short)top_yaw_idx,   top_yaw_val);

    char msg[64];
        sprintf(msg, "Pitch: class=%d, score=%.3f, angle=%.2f deg\n Yaw:class=%d, score=%.3f, angle=%.2f deg\n ", top_pitch_idx, top_pitch_val, pitch_angle,top_yaw_idx, top_yaw_val, yaw_angle);
        print_to_console(msg);

    return true;
}
