################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/ai_application/image_classification/mera/compute_sub_0000.c \
../src/ai_application/image_classification/mera/compute_sub_0002.c \
../src/ai_application/image_classification/mera/kernel_library_int.c \
../src/ai_application/image_classification/mera/kernel_library_utils.c \
../src/ai_application/image_classification/mera/model.c \
../src/ai_application/image_classification/mera/sub_0000_command_stream.c \
../src/ai_application/image_classification/mera/sub_0000_invoke.c \
../src/ai_application/image_classification/mera/sub_0000_model_data.c \
../src/ai_application/image_classification/mera/sub_0000_tensors.c \
../src/ai_application/image_classification/mera/sub_0001_command_stream.c \
../src/ai_application/image_classification/mera/sub_0001_invoke.c \
../src/ai_application/image_classification/mera/sub_0001_model_data.c \
../src/ai_application/image_classification/mera/sub_0001_tensors.c 

CREF += \
Gopi2.cref 

C_DEPS += \
./src/ai_application/image_classification/mera/compute_sub_0000.d \
./src/ai_application/image_classification/mera/compute_sub_0002.d \
./src/ai_application/image_classification/mera/kernel_library_int.d \
./src/ai_application/image_classification/mera/kernel_library_utils.d \
./src/ai_application/image_classification/mera/model.d \
./src/ai_application/image_classification/mera/sub_0000_command_stream.d \
./src/ai_application/image_classification/mera/sub_0000_invoke.d \
./src/ai_application/image_classification/mera/sub_0000_model_data.d \
./src/ai_application/image_classification/mera/sub_0000_tensors.d \
./src/ai_application/image_classification/mera/sub_0001_command_stream.d \
./src/ai_application/image_classification/mera/sub_0001_invoke.d \
./src/ai_application/image_classification/mera/sub_0001_model_data.d \
./src/ai_application/image_classification/mera/sub_0001_tensors.d 

OBJS += \
./src/ai_application/image_classification/mera/compute_sub_0000.o \
./src/ai_application/image_classification/mera/compute_sub_0002.o \
./src/ai_application/image_classification/mera/kernel_library_int.o \
./src/ai_application/image_classification/mera/kernel_library_utils.o \
./src/ai_application/image_classification/mera/model.o \
./src/ai_application/image_classification/mera/sub_0000_command_stream.o \
./src/ai_application/image_classification/mera/sub_0000_invoke.o \
./src/ai_application/image_classification/mera/sub_0000_model_data.o \
./src/ai_application/image_classification/mera/sub_0000_tensors.o \
./src/ai_application/image_classification/mera/sub_0001_command_stream.o \
./src/ai_application/image_classification/mera/sub_0001_invoke.o \
./src/ai_application/image_classification/mera/sub_0001_model_data.o \
./src/ai_application/image_classification/mera/sub_0001_tensors.o 

MAP += \
Gopi2.map 


# Each subdirectory must supply rules for building sources it contributes
src/ai_application/image_classification/mera/%.o: ../src/ai_application/image_classification/mera/%.c
	@echo 'Building file: $<'
	$(file > $@.in,-mcpu=cortex-m85 -mthumb -mlittle-endian -mfloat-abi=hard -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing -fmessage-length=0 -funsigned-char -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Waggregate-return -Wno-parentheses-equality -Wfloat-equal -g3 -std=c99 -flax-vector-conversions -fshort-enums -fno-unroll-loops -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src" -I"." -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc\\api" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\inc\\instances" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\src\\rm_freertos_port" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\aws\\FreeRTOS\\FreeRTOS\\Source\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS_6\\CMSIS\\Core\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_gen" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\fsp_cfg\\bsp" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\fsp_cfg" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra_cfg\\aws" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\common" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\face_detection" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\camera_layer" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\display_layer" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\fsp_custom" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\time_counter" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\console_output" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\external_memory" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\tes\\dave2d\\inc" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-View\\EventRecorder\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-View\\EventRecorder\\Config" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ruy" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\gemmlowp" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\tflite-micro" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\crc\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\ethosu_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\layer_by_layer_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\arm_profiler\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-software\\lib\\ethosu_monitor\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\ethos-u-core-driver\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\fsp\\src\\rm_ethosu" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-DSP\\PrivateInclude" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-DSP\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\npu\\flatbuffers\\include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-NN\\Include" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\ra\\arm\\CMSIS-NN" -I"C:\\Users\\Rajarajeswari\\e2_studio\\work\\ruhmi-framework-mcu-release-2025-06-30\\application_examples\\Gopi2\\src\\ai_application\\image_classification" -D_RENESAS_RA_ -D_RA_CORE=CPU0 -DETHOSU55 -DETHOSU_ARCH=u55 -D_RA_ORDINAL=1 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -x c "$<" -c -o "$@")
	@clang --target=arm-none-eabi @"$@.in"

