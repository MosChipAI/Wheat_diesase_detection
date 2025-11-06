#ifndef __SUB_FACE_INVOKE_H__
#define __SUB_FACE_INVOKE_H__

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

// Declare arenas
extern uint8_t sub_FACE_arena[442368];

// Fast scratch arena not used for Ethos-U55
// We will not create it for now and reuse the address of the other arena
extern uint8_t* sub_FACE_fast_scratch; // size: 442368

int sub_FACE_invoke(bool clean_outputs);


#endif // __SUB_FACE_INVOKE_H__
