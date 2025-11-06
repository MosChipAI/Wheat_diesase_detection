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
#include "ImgClassProcessing.hpp"
#include "ImageUtils.hpp"
#include "ethosu_log.h"
#include "log_macros.h"


#include "ai_application_config.h"

namespace arm {
namespace app {

    ImgClassPostProcess::ImgClassPostProcess(TfLiteTensor* pitchTensor,TfLiteTensor* yawTensor, Classifier& classifier,
                                             std::vector<ClassificationResult>& results)
            :m_pitchTensor{pitchTensor},
             m_yawTensor{yawTensor},
             m_imgClassifier{classifier},
             m_results{results}
    {}

    bool ImgClassPostProcess::DoPostProcess()
    {
//        bool success = this->m_imgClassifier.GetClassificationResults(
//                   this->m_outputTensor, this->m_results,
//                   AI_MAX_DETECTION_NUM, false);

       std::vector<ClassificationResult> pitchResults;
       std::vector<ClassificationResult> yawResults;

       /* Treat outputTensor[0] as pitch and [1] as yaw */
       bool pitch_results = this->m_imgClassifier.GetClassificationResults(
           this->m_pitchTensor, pitchResults,
           AI_MAX_DETECTION_NUM_GAZE, false); //@@

       bool yaw_results = this->m_imgClassifier.GetClassificationResults(
           this->m_yawTensor, yawResults,
           AI_MAX_DETECTION_NUM_GAZE, false);

            /* Print pitch result */
        if (!pitchResults.empty()) {
            auto& topPitch = pitchResults[0];
            info("Pitch top class: %d (score: %.3f)",
                 topPitch.m_labelIdx, topPitch.m_normalisedVal);
            m_results.push_back(topPitch);
        }

        /* Print yaw result */
        if (!yawResults.empty()) {
            auto& topYaw = yawResults[0];
            info("Yaw top class: %d (score: %.3f)",
                 topYaw.m_labelIdx, topYaw.m_normalisedVal);
            m_results.push_back(topYaw);
        }

        /* Print pitch result */
        if (!pitchResults.empty()) {
            printf("Pitch top class: %d (score: %.3f)\n",
                   pitchResults[0].m_labelIdx,
                   pitchResults[0].m_normalisedVal);
        }

        /* Print yaw result */
        if (!yawResults.empty()) {
            printf("Yaw top class: %d (score: %.3f)\n",
                   yawResults[0].m_labelIdx,
                   yawResults[0].m_normalisedVal);
        }

       return pitch_results && yaw_results;

    }

} /* namespace app */
} /* namespace arm */
