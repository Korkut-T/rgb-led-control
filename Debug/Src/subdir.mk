################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/interrupt_service_routines.c \
../Src/kt_hal.c \
../Src/kt_usart.c \
../Src/led_driver.c \
../Src/led_state_machine.c \
../Src/main.c \
../Src/peripheral_init.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/interrupt_service_routines.o \
./Src/kt_hal.o \
./Src/kt_usart.o \
./Src/led_driver.o \
./Src/led_state_machine.o \
./Src/main.o \
./Src/peripheral_init.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/interrupt_service_routines.d \
./Src/kt_hal.d \
./Src/kt_usart.d \
./Src/led_driver.d \
./Src/led_state_machine.d \
./Src/main.d \
./Src/peripheral_init.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F0 -DNUCLEO_F042K6 -DSTM32F042K6Tx -c -I../Inc -I../../STM32CubeF0-master/Drivers/CMSIS/Device/ST/STM32F0xx/Include -I../../STM32CubeF0-master/Drivers/CMSIS/Core/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/interrupt_service_routines.cyclo ./Src/interrupt_service_routines.d ./Src/interrupt_service_routines.o ./Src/interrupt_service_routines.su ./Src/kt_hal.cyclo ./Src/kt_hal.d ./Src/kt_hal.o ./Src/kt_hal.su ./Src/kt_usart.cyclo ./Src/kt_usart.d ./Src/kt_usart.o ./Src/kt_usart.su ./Src/led_driver.cyclo ./Src/led_driver.d ./Src/led_driver.o ./Src/led_driver.su ./Src/led_state_machine.cyclo ./Src/led_state_machine.d ./Src/led_state_machine.o ./Src/led_state_machine.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/peripheral_init.cyclo ./Src/peripheral_init.d ./Src/peripheral_init.o ./Src/peripheral_init.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

