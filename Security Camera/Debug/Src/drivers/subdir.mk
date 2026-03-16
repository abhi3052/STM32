################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/drivers/main.c 

OBJS += \
./Src/drivers/main.o 

C_DEPS += \
./Src/drivers/main.d 


# Each subdirectory must supply rules for building sources it contributes
Src/drivers/%.o Src/drivers/%.su Src/drivers/%.cyclo: ../Src/drivers/%.c Src/drivers/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32F401xC -DSTM32F401CCUx -DSTM32 -DSTM32F4 -c -I../Inc -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Device/ST/STM32F4xx/Include" -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-drivers

clean-Src-2f-drivers:
	-$(RM) ./Src/drivers/main.cyclo ./Src/drivers/main.d ./Src/drivers/main.o ./Src/drivers/main.su

.PHONY: clean-Src-2f-drivers

