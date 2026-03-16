################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/drivers/mcu/exti.c \
../Src/drivers/mcu/gpio.c \
../Src/drivers/mcu/i2c.c \
../Src/drivers/mcu/uart.c 

OBJS += \
./Src/drivers/mcu/exti.o \
./Src/drivers/mcu/gpio.o \
./Src/drivers/mcu/i2c.o \
./Src/drivers/mcu/uart.o 

C_DEPS += \
./Src/drivers/mcu/exti.d \
./Src/drivers/mcu/gpio.d \
./Src/drivers/mcu/i2c.d \
./Src/drivers/mcu/uart.d 


# Each subdirectory must supply rules for building sources it contributes
Src/drivers/mcu/%.o Src/drivers/mcu/%.su Src/drivers/mcu/%.cyclo: ../Src/drivers/mcu/%.c Src/drivers/mcu/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32F401xC -DSTM32F401CCUx -DSTM32 -DSTM32F4 -c -I../Inc -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Device/ST/STM32F4xx/Include" -I"E:/2.STM32_Projects/Security Camera/Chip_header/CMSIS/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-drivers-2f-mcu

clean-Src-2f-drivers-2f-mcu:
	-$(RM) ./Src/drivers/mcu/exti.cyclo ./Src/drivers/mcu/exti.d ./Src/drivers/mcu/exti.o ./Src/drivers/mcu/exti.su ./Src/drivers/mcu/gpio.cyclo ./Src/drivers/mcu/gpio.d ./Src/drivers/mcu/gpio.o ./Src/drivers/mcu/gpio.su ./Src/drivers/mcu/i2c.cyclo ./Src/drivers/mcu/i2c.d ./Src/drivers/mcu/i2c.o ./Src/drivers/mcu/i2c.su ./Src/drivers/mcu/uart.cyclo ./Src/drivers/mcu/uart.d ./Src/drivers/mcu/uart.o ./Src/drivers/mcu/uart.su

.PHONY: clean-Src-2f-drivers-2f-mcu

