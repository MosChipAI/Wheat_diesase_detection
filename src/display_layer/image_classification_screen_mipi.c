/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
/**********************************************************************************************************************
 * File Name    : image_classification_screen_mipi.c
 * Version      : .
 * Description  : The image classification screen display on mipi lcd.
 *********************************************************************************************************************/
/***************************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***************************************************************************************************************************/

#include "hal_data.h"
#include <stdio.h>

#include "common_util.h"

#include "camera_layer.h"
#include "display_layer.h"
#include "bg_font_18_full.h"

#include "time_counter.h"

#include "display_layer_config.h"

#include "application_config.h"
#include "ai_application_config.h"
#include "Labels.h"

/***************************************************************************************************************************
 * Macro definitions
 * Refer to the application note for the physical definition of these values
 ***************************************************************************************************************************/

/***************************************************************************************************************************
 * Typedef definitions
 ***************************************************************************************************************************/

/***************************************************************************************************************************
 * Imported global variables and functions (from other files)
 ***************************************************************************************************************************/

/***************************************************************************************************************************
 * Exported global variables and functions (to be accessed by other files)
 ***************************************************************************************************************************/

void  do_image_classification_screen(bool ai_result_new);

static uint8_t exe_count_print_static_text = 0;

static char local_str[5][32] = {0};
static char local_prob[5][8] = {0};

extern float pitch_angle;  /* from MainLoop_img.cc */
extern float yaw_angle;

/***************************************************************************************************************************
 * Private global variables and functions
 ***************************************************************************************************************************/
static void print_static_text (void);
static void display_camera_image(void);
static void draw_gaze_dot(float pitch, float yaw);
#define CAMERA_WIDTH    224   // camera capture width
#define CAMERA_HEIGHT   224   // camera capture height

// --- Global detection box ---
typedef struct {
    int x;
    int y;
    int w;
    int h;
} DetectionBox;

// This should be updated elsewhere in your code when a detection occurs
DetectionBox g_detected_box = {0, 0, 0, 0}; 
float g_pitch_rad = 0.0f;
float g_yaw_rad   = 0.0f;

// Optional manual offsets (tune if arrow looks shifted)
#define OFFSET_X  (0)
#define OFFSET_Y  (0)
#define DOT_RADIUS 4
#define ARROW_SCALE 5
#define M_PI 3.14159265358979323846
#define MAX_YAW_DEG   42.0f   // horizontal angle range (left-right)
#define MAX_PITCH_DEG 42.0f   // vertical angle range (up-down)
#define MAX_STR_LEN 15

/***********************************************************************
 * Draw gaze arrow from pitch & yaw values
 * pitch_angle : up/down (-42° .. +42°)
 * yaw_angle   : left/right (-42° .. +42°)
 ***********************************************************************/
/***********************************************************************
 * Draw gaze arrow from pitch & yaw values
 ***********************************************************************/
/***********************************************************************
 * Draw gaze arrow from pitch & yaw (converted from Python reference)
 ***********************************************************************/
// static void draw_gaze_arrow(float pitch_rad, float yaw_rad)
// {
//     float scale = CAMERA_IMAGE_SCALING;

//     // Scaled camera dimensions
//     int scaled_w = (int)(CAMERA_WIDTH * scale);
//     int scaled_h = (int)(CAMERA_HEIGHT * scale);

//     // Offsets due to centering + cropping
//     int offset_x = (DISPLAY_SCREEN_WIDTH  - scaled_w) / 2;
//     int offset_y = (DISPLAY_SCREEN_HEIGHT - scaled_h) / 2;

//     // Camera center in LCD coordinates
//     int cx = offset_x + scaled_w / 2 + OFFSET_X;
//     int cy = offset_y + scaled_h / 2 + OFFSET_Y;

//     // Arrow origin: center of detection box in LCD coordinates
//     // int cx, cy;
//     // if (g_detected_box.w > 0 && g_detected_box.h > 0) {
//     //     // Center of detection box
//     //     cx = offset_x + (int)(g_detected_box.x * CAMERA_IMAGE_SCALING)
//     //                + (int)(g_detected_box.w * CAMERA_IMAGE_SCALING)/2
//     //                + OFFSET_X;
//     //     cy = offset_y + (int)(g_detected_box.y * CAMERA_IMAGE_SCALING)
//     //                + (int)(g_detected_box.h * CAMERA_IMAGE_SCALING)/2
//     //                + OFFSET_Y;
//     // } else {
//     //     // Center of camera image
//     //     cx = offset_x + scaled_w/2 + OFFSET_X;
//     //     cy = offset_y + scaled_h/2 + OFFSET_Y;
//     // }

//     // Arrow length relative to screen height
//     float arrow_len = (float)(DISPLAY_SCREEN_HEIGHT / 6);

//     // LCD coordinate system:
//     //  - yaw > 0 → right
//     //  - pitch > 0 → down
//     int tx = cx + (int)(arrow_len * sinf(g_yaw_rad));
//     int ty = cy + (int)(arrow_len * sinf(g_pitch_rad));

//     // Clamp arrow inside screen
//     if(tx < 0) tx = 0;
//     if(tx > DISPLAY_SCREEN_WIDTH - 1) tx = DISPLAY_SCREEN_WIDTH - 1;
//     if(ty < 0) ty = 0;
//     if(ty > DISPLAY_SCREEN_HEIGHT - 1) ty = DISPLAY_SCREEN_HEIGHT - 1;

//     // --- Draw the arrow ---
//     d2_setcolor(d2_handle, 0, 0xFF00FF00); // green
//     d2_renderline(d2_handle, cx << 4, cy << 4, tx << 4, ty << 4, 3 << 4, 0);

//     // --- Draw red dot at the arrow tip ---
//     d2_setcolor(d2_handle, 0, 0xFFFF0000); // red
//     d2_rendercircle(d2_handle, tx << 4, ty << 4, 4 << 4, 0);
// }

static void draw_gaze_arrow(float pitch_val, float yaw_val)
{
    float scale = CAMERA_IMAGE_SCALING;

    // 1) Camera capture image raw center
    int cx_img = CAMERA_CAPTURE_IMAGE_WIDTH  / 2;
    int cy_img = CAMERA_CAPTURE_IMAGE_HEIGHT / 2;

    // 2) Scale to displayed size
    int cx = (int)(cx_img * scale);
    int cy = (int)(cy_img * scale);

    // 3) Optional manual tweak if you want to shift it a bit
    cx += OFFSET_X;
    cy += OFFSET_Y;

    // 4) Arrow length relative to camera capture height
    // float arrow_len = (float)(CAMERA_CAPTURE_IMAGE_HEIGHT / 4);
    float arrow_scale = 0.50f; // 66% of the smaller dimension
    int max_len_width  = (int)(CAMERA_CAPTURE_IMAGE_WIDTH * arrow_scale);
    int max_len_height = (int)(CAMERA_CAPTURE_IMAGE_HEIGHT * arrow_scale);
    float arrow_len = (float)((max_len_width < max_len_height) ? max_len_width : max_len_height);

    // 5) Calculate tip using *pitch/yaw values* directly
    int tx = cx + (int)(arrow_len * sinf(yaw_val));
    int ty = cy + (int)(arrow_len * sinf(pitch_val));

    // 6) Clamp inside camera capture size (safety)
    if (tx < 0) tx = 0;
    if (tx > CAMERA_CAPTURE_IMAGE_WIDTH - 1) tx = CAMERA_CAPTURE_IMAGE_WIDTH - 1;
    if (ty < 0) ty = 0;
    if (ty > CAMERA_CAPTURE_IMAGE_HEIGHT - 1) ty = CAMERA_CAPTURE_IMAGE_HEIGHT - 1;

    // --- Draw arrow ---
    d2_setcolor(d2_handle, 0, 0xFF00FF00); // green
    d2_renderline(d2_handle, cx << 4, cy << 4, tx << 4, ty << 4, 3 << 4, 0);

    // --- Draw red dot at tip ---
    d2_setcolor(d2_handle, 0, 0xFFFF0000); // red
    d2_rendercircle(d2_handle, tx << 4, ty << 4, 4 << 4, 0);
}


/*********************************************************************************************************************
 *  display_camera_image function
 *  			 This function selects the rotated camera image buffer in QVGA mode 240x320 format and
 *  			 displays in VGA 480x640 format at the center of the mipi lcd.
 *  @param   	None
 *  @retval     None.
***********************************************************************************************************************/
static void display_camera_image(void)
{
	/* Specify camera input. */
    /* Note: The MIPI-DSI display panel of EK-RA8D1 prefers 90-degrees counter-clock-wised rotated image. Therefore input raw data of camera capture image. */
	d2_setblitsrc(d2_handle, (void *)&camera_capture_image_rgb565[0], CAMERA_CAPTURE_IMAGE_WIDTH, CAMERA_CAPTURE_IMAGE_WIDTH, CAMERA_CAPTURE_IMAGE_HEIGHT, d2_mode_rgb565);

	/* display as VGA 640x480 on mipi lcd */
	d2_blitcopy(d2_handle,
	            (d2_s32) CAMERA_CAPTURE_IMAGE_WIDTH, (d2_s32) CAMERA_CAPTURE_IMAGE_HEIGHT, // Source width/height
	            (d2_blitpos) 0, (d2_blitpos) 0,                                          // Source position
	            (d2_width) ((uint32_t)(CAMERA_CAPTURE_IMAGE_WIDTH * CAMERA_IMAGE_SCALING) << 4), (d2_width) ((uint32_t)(CAMERA_CAPTURE_IMAGE_HEIGHT * CAMERA_IMAGE_SCALING) << 4),   // Destination size width/height
	            (d2_point) (0 << 4), (d2_point) (0 << 4), // Destination offset position
	            d2_tm_filter);
}

/*********************************************************************************************************************
 *  print_static_text function
 *  This function prints the static text which does not change based on inference result.
 *  @param   	None
 *  @retval     None
***********************************************************************************************************************/
static void print_static_text(void)
{
    char buf[32];  // buffer for text

    /* show model information */
    print_bg_font_18(d2_handle, 820,  50, DISPLAY_FONT_SCALING, (char*)"Model:");
    print_bg_font_18(d2_handle, 820,  90, DISPLAY_FONT_SCALING, (char*)"MobileNet");
    print_bg_font_18(d2_handle, 820, 120, DISPLAY_FONT_SCALING, (char*)"V1");

    /* show inference time in ms */
    print_bg_font_18(d2_handle, 820, 200, DISPLAY_FONT_SCALING, (char*)"Inference");
    print_bg_font_18(d2_handle, 820, 230, DISPLAY_FONT_SCALING, (char*)"time:");

    /* show pitch value */
    sprintf(buf, "Pitch: %.2f", g_pitch_rad);
    print_bg_font_18(d2_handle, 820, 320, DISPLAY_FONT_SCALING, buf);

    /* show yaw value */
    sprintf(buf, "Yaw: %.2f", g_yaw_rad);
    print_bg_font_18(d2_handle, 820, 380, DISPLAY_FONT_SCALING, buf);
}


/*********************************************************************************************************************
 *  print_inf_time function
 *  This function prints the time used in the previously finished inference.
 *  @param      None
 *  @retval     None
***********************************************************************************************************************/
static void print_inf_time(void)
{
    uint32_t time = (uint32_t)(application_processing_time.ai_inference_time_ms); // ms

    // Clear last draw
    print_bg_font_18(d2_handle, 820, 280, DISPLAY_FONT_SCALING,  "             ");
    //print_bg_font_18(d2_handle, 820, 430, DISPLAY_FONT_SCALING,  "       ");

    // update string on display
    char time_str[8] = {'0', '0', '0', '0', ' ', 'm', 's', '\0'};
    time_str[0] += (char)(time / 1000);
    time_str[1] += (char)((time / 100) % 10);
    time_str[2] += (char)((time / 10) % 10);
    time_str[3] += (char)(time % 10);
    print_bg_font_18(d2_handle, 820, 280, DISPLAY_FONT_SCALING, (char*)time_str);
}

void process_str(const char* input, char* output, int max_len) {
    int i;
    for (i = 0; input[i] != '\0' && i < max_len - 1; i++) {
        if (input[i] == ',') {
            break;
        }
        output[i] = input[i];
    }
    for(; i < max_len - 1; i++){
        output[i] = ' ';
    }
    output[max_len - 1] = '\0';
}

/*********************************************************************************************************************
 *  do_image_classification_screen function: display the camera image and image classification result on the mipi lcd
 *  @param       None
 *  @retval      None
***********************************************************************************************************************/
void do_image_classification_screen(bool ai_result_new)
{
    vision_ai_app_err_t vision_ai_status = VISION_AI_APP_SUCCESS;
    const char** labels = getLabelPtr();
    if(!(xEventGroupGetBits(g_ai_app_event) & DISPLAY_PAUSE))
    {
        /* Wait for vertical blanking period */
        xEventGroupWaitBits(g_ai_app_event, GLCDC_VSYNC, pdFALSE, pdTRUE, 1);

        graphics_start_frame();

        /* show static information */
        display_camera_image();

        /* Print static test */
        if(exe_count_print_static_text < 2)
        {
            print_static_text();
            exe_count_print_static_text++;
        }
        d2_point vpos = 320;
        d2_point hpos = 830;
        /* if a new inference has finished, update the detection result: bounding box and number of faces */
        if(ai_result_new)
        {
//            for(uint8_t i = 0; i < AI_MAX_DETECTION_NUM; i++)
//            {
//                //print_bg_font_18(d2_handle, 820, 300 + 30*i, DISPLAY_FONT_SCALING, (char*)"Inference");
//
//                char processed_str[MAX_STR_LEN] = {0};
//
//                process_str(labels[g_ai_classification[i].category], processed_str, MAX_STR_LEN);
//                sprintf(local_str[i],"%s            ", processed_str);
//                local_str[i][MAX_STR_LEN] = '\0';
//                memset(&local_str[i][strlen(processed_str)], ' ', strlen(local_str[i])-1);
//
//                sprintf(local_prob[i],"%02d%%  ", (size_t)(g_ai_classification[i].prob * 100.0f));
//                local_prob[i][5] = '\0';
//                print_bg_font_18(d2_handle, hpos, vpos + 30*i, NORMAL_FONT_SCALING, (char*)local_prob[i]);
//                print_bg_font_18(d2_handle, hpos + 50, vpos + 30*i, NORMAL_FONT_SCALING, (char*)local_str[i]);
//            }

            draw_gaze_arrow(pitch_angle, yaw_angle);
        }

        print_inf_time();

        /* Wait for previous frame rendering to finish, then finalize this frame and flip the buffers */
        graphics_end_frame();
    }
}




