#include "sub_0001_tensors.h"

const TensorInfo sub_0001_tensors[] = {
  { "_split_1_command_stream", 2, 2652, "COMMAND_STREAM", 0xffffffff },
  { "_split_1_flash", 3, 57440, "MODEL", 0xffffffff },
  { "_split_1_scratch", 4, 1179648, "ARENA", 0x0 },
  { "_split_1_scratch_fast", 5, 1179648, "FAST_SCRATCH", 0x0 },
  { "serving_default_input1_0_10186", 6, 36864, "INPUT_TENSOR", 0x90000 },
  { "StatefulPartitionedCall_1_70060_10098", 1, 1080, "OUTPUT_TENSOR", 0x3600 },
  { "StatefulPartitionedCall_0_70059_10093", 0, 4320, "OUTPUT_TENSOR", 0x3a40 },
};

const size_t sub_0001_tensors_count = sizeof(sub_0001_tensors) / sizeof(sub_0001_tensors[0]);

// Addresses for each input and output buffer inside of the arena
const uint32_t sub_0001_address_serving_default_input1_0_10186 = 0x90000;
const uint32_t sub_0001_address_StatefulPartitionedCall_1_70060_10098 = 0x3600;
const uint32_t sub_0001_address_StatefulPartitionedCall_0_70059_10093 = 0x3a40;

