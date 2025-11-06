/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
/**********************************************************************************************************************
 * File Name    : ai_inference_thread_entry.c
 * Description  : This file defines the entry function of the ai thread and activates the inference. It also includes
 *                the image pre processing before inference.
 **********************************************************************************************************************/
#include "ai_inference_thread.h"

#include <stdio.h>
#include "common_util.h"
#include "common_data.h"

#include "camera_layer.h"
#include "camera_utils.h"

#include "application_config.h"
#include "ai_application_config.h"

#include "time_counter.h"

#include "model_common.h" //@@ Added this for gopi implementation

/***************************************************************************************************************************
 * Macro definitions
 ***************************************************************************************************************************/
#define AI_THREAD_YIELD                     (25)

/***************************************************************************************************************************
 * Typedef definitions
 ***************************************************************************************************************************/
/***************************************************************************************************************************
 * Imported global variables and functions (from other files)
 ***************************************************************************************************************************/

/* Inference engine input buffer */
#if (AI_INPUT_IMAGE_ALLOCATION_FACE == ALLOCATE_TO_ONCHIP_RAM)  //@@HCK  buffer needs to be the larger of the two
int8_t model_buffer_int8[AI_INPUT_IMAGE_WIDTH_GAZE * AI_INPUT_IMAGE_HEIGHT_GAZE * AI_INPUT_IMAGE_BYTE_PER_PIXEL_GAZE] BSP_ALIGN_VARIABLE(8);
#elif (AI_INPUT_IMAGE_ALLOCATION == ALLOCATE_TO_SDRAM)
int8_t model_buffer_int8[AI_INPUT_IMAGE_WIDTH_FACE * AI_INPUT_IMAGE_HEIGHT_FACE * AI_INPUT_IMAGE_BYTE_PER_PIXEL_FACE] BSP_PLACE_IN_SECTION(".sdram")  BSP_ALIGN_VARIABLE(8);
#else
#error "Add your preferred buffer definition"
#endif
uint32_t model_buffer_int8_size = sizeof(model_buffer_int8); //@@DWR this may be an issue

extern vision_ai_app_err_t face_detection(void);
extern vision_ai_app_err_t image_classification(void);

/***************************************************************************************************************************
 * Exported global variables and functions (to be accessed by other files)
 ***************************************************************************************************************************/

st_ai_detection_point_t g_ai_detection[AI_MAX_DETECTION_NUM_FACE] = {};
st_ai_classification_point_t g_ai_classification[AI_MAX_DETECTION_NUM_GAZE] = {}; //@@ this could be a union to save a little space

void update_detection_result(uint16_t index, signed short  x, signed short  y, signed short  w, signed short  h);

/***************************************************************************************************************************
 * Private global variables and functions
 ***************************************************************************************************************************/


/*********************************************************************************************************************
 *  Read the face detection result to a buffer which will be used by the mipi display function.
 *  @param[IN]   index: index of the image in the result list
 *  @param[IN]   x: x coordinate of the bottom left corner
 *  @param[IN]   y: y coordinate of the bottom left corner
 *  @param[IN]   w: width of the face detected
 *  @param[IN]   h: height of the face detected
 *  @retval      None
***********************************************************************************************************************/
void update_detection_result(uint16_t index, signed short  x, signed short  y, signed short  w, signed short  h)
{
    if(index < AI_MAX_DETECTION_NUM_FACE)
    {
        g_ai_detection[index].m_x = x;
        g_ai_detection[index].m_y = y;
        g_ai_detection[index].m_w = w;
        g_ai_detection[index].m_h = h;
    }
}
void update_classification_result(unsigned index, unsigned short category, float probability)
{
    if(index < AI_MAX_DETECTION_NUM_GAZE)
    {
        g_ai_classification[index].prob = probability;
        g_ai_classification[index].category = category;
    }
    if(index == (AI_MAX_DETECTION_NUM_GAZE - 1)) {
        float sum = 1e-6;
        for(uint32_t i = 0; i < AI_MAX_DETECTION_NUM_GAZE; i++) {
            sum += g_ai_classification[i].prob;
        }
        for(uint32_t i = 0; i < AI_MAX_DETECTION_NUM_GAZE; i++) {
            g_ai_classification[i].prob /= sum;
        }
    }
}
#include "tensorflow/lite/micro/cortex_m_generic/debug_log_callback.h"

static void print_log(const char* s)
{
    printf("%s\n", s);
}
volatile int olroy=0;
/*********************************************************************************************************************
 *  AI thread entry function. The image will be processed prior to inference.
 *  The image processing and inference is repeatedly carried out in this thread.
 *  @param[IN]      void *pvParameters, contains TaskHandle_t, not used.
 *  @retval      None
***********************************************************************************************************************/
void ai_inference_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    vision_ai_app_err_t vision_ai_status = VISION_AI_APP_SUCCESS;
//@@ --- added these calls to open switch interrupts
R_ICU_ExternalIrqOpen(&g_external_irq_sw1_ctrl, &g_external_irq_sw1_cfg);
R_ICU_ExternalIrqEnable(&g_external_irq_sw1_ctrl);
R_ICU_ExternalIrqOpen(&g_external_irq_sw2_ctrl, &g_external_irq_sw2_cfg);
R_ICU_ExternalIrqEnable(&g_external_irq_sw2_ctrl);
//@@ ---
    /* Wait for display and camera initialization complete */
    xEventGroupWaitBits(g_ai_app_event, (HARDWARE_DISPLAY_INIT_DONE | HARDWARE_CAMERA_INIT_DONE), pdFALSE, pdTRUE, portMAX_DELAY);

    RM_ETHOSU_Open(&g_rm_ethosu0_ctrl, &g_rm_ethosu0_cfg);

    xEventGroupSetBits(g_ai_app_event, HARDWARE_ETHOSU_INIT_DONE);

    RegisterDebugLogCallback(print_log);

    if(VISION_AI_APP_SUCCESS != vision_ai_status )
    {
        handle_error(VISION_AI_APP_ERR_AI_INIT);
    }

    xEventGroupSetBits(g_ai_app_event, SOFTWARE_AI_INFERENCE_INIT_DONE);
    //@@DBG for(int i = 0; i < AI_MAX_DETECTION_NUM_FACE; i++)
    //@@DBG{
    //@@DBG   memset(&g_ai_detection[i], 0, sizeof(g_ai_detection[i]));
    //@@DBG}
    g_inference_skip = 4;
    while (true)
    {
        xEventGroupWaitBits(g_ai_app_event, AI_INFERENCE_INPUT_IMAGE_READY, pdTRUE, pdTRUE, portMAX_DELAY);
        //@@------------------------
        //@@ Added an event flag called SWAP_MODELS that, when set, will toggle between the two
        //@@------------------------
        if ((xEventGroupGetBits(g_ai_app_event) & SWAP_MODELS) != 0)  //@@
        {                                                             //@@
            g_current_model = (g_current_model == MODEL_GAZE_CLASSIFICATION) ? MODEL_FACE_DETECTION : MODEL_GAZE_CLASSIFICATION; //@@
            xEventGroupClearBits(g_ai_app_event, SWAP_MODELS);        //@@
            g_inference_skip = MODDEL_COMMON_INFERENCE_SKIP;                                     //@@
        }
        INFERENCE_START_INDICATE_LED;
        //@@-------------------------
        //@@ added a switch to perform AI model inference for currently running model
        //@@-------------------------
        switch(g_current_model) {
            case MODEL_NOTHING:
                break;
            case MODEL_GAZE_CLASSIFICATION:
                if (g_inference_skip > 0) // allow the display thread time to prepare the input buffer.
                {
                    g_inference_skip--;
                    break;
                }
                for(int i = 0; i < AI_MAX_DETECTION_NUM_GAZE; i++)
                {
                    memset(&g_ai_classification[i], 0, sizeof(g_ai_classification[i]));
                }
                vision_ai_status = image_classification();
                break;
            case MODEL_FACE_DETECTION:

                if (g_inference_skip > 0)
                {
                    g_inference_skip--;
                    break;
                }
                for(int i = 0; i < AI_MAX_DETECTION_NUM_FACE; i++)
                {
                    memset(&g_ai_detection[i], 0, sizeof(g_ai_detection[i]));
                }
                vision_ai_status = face_detection();
                break;
                //            default:
                //                vision_ai_status = face_detection();
        }

        INFERENCE_END_INDICATE_LED;

        if(VISION_AI_APP_ERR_AI_INFERENCE == vision_ai_status)
        {
            handle_error(VISION_AI_APP_ERR_AI_INFERENCE);
        }

        xEventGroupSetBits(g_ai_app_event, AI_INFERENCE_RESULT_UPDATED);

        /*
         * Yield to the display thread. The AI thread does not need to run faster than human reaction and response time,
         * so a relatively larger delay is used. This value should not be too low; otherwise, the display thread
         * is negatively influenced. This value should be reevaluated if the system is updated.
         */
        vTaskDelay(AI_THREAD_YIELD);
    }
}
