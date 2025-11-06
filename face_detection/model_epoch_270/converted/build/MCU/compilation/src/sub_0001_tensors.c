#include "sub_0001_tensors.h"

const TensorInfo sub_0001_tensors[] = {
  { "_split_1_command_stream", 2, 161000, "COMMAND_STREAM", 0xffffffff },
  { "_split_1_flash", 3, 81200, "MODEL", 0xffffffff },
  { "_split_1_scratch", 4, 287232, "ARENA", 0x0 },
  { "_split_1_scratch_fast", 5, 287232, "FAST_SCRATCH", 0x0 },
  { "serving_default_input_0_10237", 6, 36864, "INPUT_TENSOR", 0x0 },
  { "StatefulPartitionedCall_1_70076_10124", 1, 864, "OUTPUT_TENSOR", 0x0 },
  { "StatefulPartitionedCall_0_70079_10119", 0, 3456, "OUTPUT_TENSOR", 0x360 },
};

const size_t sub_0001_tensors_count = sizeof(sub_0001_tensors) / sizeof(sub_0001_tensors[0]);

// Addresses for each input and output buffer inside of the arena
const uint32_t sub_0001_address_serving_default_input_0_10237 = 0x0;
const uint32_t sub_0001_address_StatefulPartitionedCall_1_70076_10124 = 0x0;
const uint32_t sub_0001_address_StatefulPartitionedCall_0_70079_10119 = 0x360;

