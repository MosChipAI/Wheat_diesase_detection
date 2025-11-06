/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
//@@ =========================================
//@@ Combined the two projects ai_application_config.h files
//@@ renamed AI_...  to AI_..._FACE and AI_..._GAZE
//@@ Then propagated this throughout the code.
//@@ =========================================
/**********************************************************************************************************************
 * File Name    : ai_application_config.h
 * Description  : .
 *********************************************************************************************************************/

#ifndef AI_APPLICATION_CONFIG_H_
#define AI_APPLICATION_CONFIG_H_

#include "application_config.h"

// ###################### AI INFERENCE SETTING ######################
/* AI input image */
#if 0 //@@ this is the original code
#if AI_DEMO == (FACE_DETECTION)
    #define AI_INPUT_IMAGE_WIDTH              (192)
    #define AI_INPUT_IMAGE_HEIGHT             (192)
    #define AI_INPUT_IMAGE_BYTE_PER_PIXEL     (1)
    /* This definition selects how many faces will be presented in the detection result */
    #define AI_MAX_DETECTION_NUM              (20)
#else
    #define AI_INPUT_IMAGE_WIDTH              (224)
    #define AI_INPUT_IMAGE_HEIGHT             (224)
    #define AI_INPUT_IMAGE_BYTE_PER_PIXEL     (3)
    /* This definition selects how many objects will be presented in the detection result */
    #define AI_MAX_DETECTION_NUM              (5)
#endif
#else
    #define AI_INPUT_IMAGE_WIDTH_FACE              (192)
    #define AI_INPUT_IMAGE_HEIGHT_FACE             (192)
    #define AI_INPUT_IMAGE_BYTE_PER_PIXEL_FACE     (1)
    /* This definition selects how many faces will be presented in the detection result */
    #define AI_MAX_DETECTION_NUM_FACE              (20)

    #define AI_INPUT_IMAGE_WIDTH_GAZE              (224)
    #define AI_INPUT_IMAGE_HEIGHT_GAZE             (224)
    #define AI_INPUT_IMAGE_BYTE_PER_PIXEL_GAZE     (3)
    /* This definition selects how many objects will be presented in the detection result */
    #define AI_MAX_DETECTION_NUM_GAZE              (5)
#endif
//@@ moved from the individual MainLoop
//@@ needs to be larger of the two models.  GAZE is bigger.
#define IMAGE_DATA_SIZE  (AI_INPUT_IMAGE_WIDTH_GAZE * AI_INPUT_IMAGE_HEIGHT_GAZE * AI_INPUT_IMAGE_BYTE_PER_PIXEL_GAZE)
//@@ needed for the image classification 
    #define NUM_BINS                          (28)

    #if NUM_BINS == 28
        #define ANGLE_RANGE                   (42)
    #elif NUM_BINS == 90
        #define ANGLE_RANGE                   (180)
    #else
        #error "Unsupported NUM_BINS value. Use 28 or 90."
#endif
    #define BIN_WIDTH ((float)ANGLE_RANGE / (float)NUM_BINS)
#endif /* AI_APPLICATION_CONFIG_H_ */
