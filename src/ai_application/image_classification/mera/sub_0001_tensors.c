#include "sub_0001_tensors.h"

const TensorInfo sub_0001_tensors[] = {
  { "_split_1_command_stream", 2, 52104, "COMMAND_STREAM", 0xffffffff },
  { "_split_1_flash", 3, 576928, "MODEL", 0xffffffff },
  { "_split_1_scratch", 4, 307200, "ARENA", 0x0 },
  { "_split_1_scratch_fast", 5, 307200, "FAST_SCRATCH", 0x0 },
  { "serving_default_input_image_0_10051", 6, 110592, "INPUT_TENSOR", 0x30000 },
  { "StatefulPartitionedCall_1_70027_10083", 1, 90, "OUTPUT_TENSOR", 0x200 },
  { "StatefulPartitionedCall_0_70025_10080", 0, 90, "OUTPUT_TENSOR", 0x0 },
};

const size_t sub_0001_tensors_count = sizeof(sub_0001_tensors) / sizeof(sub_0001_tensors[0]);

// Addresses for each input and output buffer inside of the arena
const uint32_t sub_0001_address_serving_default_input_image_0_10051 = 0x30000;
const uint32_t sub_0001_address_StatefulPartitionedCall_1_70027_10083 = 0x200;
const uint32_t sub_0001_address_StatefulPartitionedCall_0_70025_10080 = 0x0;

