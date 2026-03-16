################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/Led.c \
../Src/main.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/time_base.c \
../Src/uart2.c 

OBJS += \
./Src/Led.o \
./Src/main.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/time_base.o \
./Src/uart2.o 

C_DEPS += \
./Src/Led.d \
./Src/main.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/time_base.d \
./Src/uart2.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DSTM32F401xC -c -I../Inc -I"E:/2.STM32_Workspace/2.Projects/03_Time_Base/Chip_header/CMSIS/Device" -I"E:/2.STM32_Workspace/2.Projects/03_Time_Base/Chip_header/CMSIS/Include" -I"E:/Built Your Own RTOS/RTOS/Chip_header/CMSIS/Device/ST/STM32F4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/Led.cyclo ./Src/Led.d ./Src/Led.o ./Src/Led.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/time_base.cyclo ./Src/time_base.d ./Src/time_base.o ./Src/time_base.su ./Src/uart2.cyclo ./Src/uart2.d ./Src/uart2.o ./Src/uart2.su

.PHONY: clean-Src

