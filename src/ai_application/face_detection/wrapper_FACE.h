#ifndef MODEL_WRAPPER_FACE_H //@@ modified this now that we have two wrappers.
#define MODEL_WRAPPER_FACE_H

#include "mera/model.h" //@@ popped this include one level up to match the classification way
#include "mera/model_io_data.h"
#include <stdint.h>

static inline uint8_t* mera_input_ptr_FACE() {          //@@ distinguish the FACE mera input pointer
    return (uint8_t*) GetModelInputPtr_image_input();
}

static inline uint8_t* mera_output1_ptr() {
    return (uint8_t*) GetModelOutputPtr_Identity_70275();
}

static inline uint8_t* mera_output2_ptr() {
    return (uint8_t*) GetModelOutputPtr_Identity_1_70284();
}

static inline void mera_invoke_FACE() {
//    memcpy(mera_input_ptr(), model_image_input, model_image_input_SIZE);
    RunModel_FACE(false);
}

#endif // MODEL_WRAPPER_H
