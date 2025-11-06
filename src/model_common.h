/*
 * model_common.h
 *
 *  Created on: Oct 1, 2025
 *      Author: daled
 */

#ifndef MODEL_COMMON_H_
#define MODEL_COMMON_H_

// number of times to skip running the model after a swap has been made
// this gives time for the input buffer to be prepared with the correct data.
#define MODDEL_COMMON_INFERENCE_SKIP 4
typedef enum e_models
{
    MODEL_FACE_DETECTION=0,
    MODEL_GAZE_CLASSIFICATION,
    MODEL_NOTHING
} models_t;

extern models_t g_current_model;
extern unsigned char g_inference_skip;

#endif /* MODEL_COMMON_H_ */
