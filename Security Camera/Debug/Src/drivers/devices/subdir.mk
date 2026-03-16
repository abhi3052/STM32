################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/drivers/devices/pir.c \
../Src/drivers/devices/ssd1306.c 

OBJS += \
./Src/drivers/devices/pir.o \
./Src/drivers/devices/ssd1306.o 

C_DEPS += \
./Src/drivers/devices/pir.d \
./Src/drivers/devices/ssd1306.d 


# Each subdirectory must supply rules for building sources it contributes
Src/drivers/devices/%.o Src/drivers/devices/%.su Src/drivers/devices/%.cyclo: ../Src/drivers/devices/%.c Src/drivers/devices/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32F401xC -DSTM32F401CCUx -DSTM32 -DSTM32F4 -c -I../Inc -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Device/ST/STM32F4xx/Include" -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-drivers-2f-devices

clean-Src-2f-drivers-2f-devices:
	-$(RM) ./Src/drivers/devices/pir.cyclo ./Src/drivers/devices/pir.d ./Src/drivers/devices/pir.o ./Src/drivers/devices/pir.su ./Src/drivers/devices/ssd1306.cyclo ./Src/drivers/devices/ssd1306.d ./Src/drivers/devices/ssd1306.o ./Src/drivers/devices/ssd1306.su

.PHONY: clean-Src-2f-drivers-2f-devices

