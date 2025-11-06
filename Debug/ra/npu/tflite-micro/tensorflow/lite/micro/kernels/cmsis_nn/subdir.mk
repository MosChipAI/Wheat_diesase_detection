################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CC_SRCS += \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/add.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/batch_matmul.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/conv.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/depthwise_conv.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/fully_connected.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/maximum_minimum.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/mul.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/pooling.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/softmax.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/svdf.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/transpose_conv.cc \
../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/unidirectional_sequence_lstm.cc 

CREF += \
Gopi2.cref 

CC_DEPS += \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/add.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/batch_matmul.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/conv.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/depthwise_conv.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/fully_connected.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/maximum_minimum.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/mul.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/pooling.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/softmax.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/svdf.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/transpose_conv.d \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/unidirectional_sequence_lstm.d 

OBJS += \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/add.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/batch_matmul.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/conv.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/depthwise_conv.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/fully_connected.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/maximum_minimum.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/mul.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/pooling.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/softmax.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/svdf.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/transpose_conv.o \
./ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/unidirectional_sequence_lstm.o 

MAP += \
Gopi2.map 


# Each subdirectory must supply rules for building sources it contributes
ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/%.o: ../ra/npu/tflite-micro/tensorflow/lite/micro/kernels/cmsis_nn/%.cc
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c++17 -flax-vector-conversions -fshort-enums -fno-unroll-loops -fno-rtti -fno-exceptions -w -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src" -I"." -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc\\api" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc\\instances" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\src\\rm_freertos_port" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\aws\\FreeRTOS\\FreeRTOS\\Source\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_gen" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\fsp_cfg\\bsp" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\fsp_cfg" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\aws" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\common" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\face_detection" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\camera_layer" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\display_layer" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\fsp_custom" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\time_counter" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\console_output" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\external_memory" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\tes\\dave2d\\inc" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-View\\EventRecorder\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-View\\EventRecorder\\Config" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ruy" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\gemmlowp" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\tflite-micro" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\crc\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\ethosu_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\layer_by_layer_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\arm_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\ethosu_monitor\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-driver\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\src\\rm_ethosu" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-DSP\\PrivateInclude" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-DSP\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\flatbuffers\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-NN\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-NN" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\image_classification" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -DETHOSU55 -DNDEBUG -DTF_LITE_STATIC_MEMORY -DFLATBUFFERS_LOCALE_INDEPENDENT=0 -DCMSIS_NN -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c++ "$<" -c -o "$@")
	@clang++ --target=arm-none-eabi @"$@.in"

