################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SISTEM/LED.c \
../SISTEM/SCI.c \
../SISTEM/buf.c \
../SISTEM/kbd.c \
../SISTEM/lcd.c \
../SISTEM/lcd_backlight.c \
../SISTEM/lcd_ili9341.c \
../SISTEM/periodic_services.c \
../SISTEM/timing_utils.c \
../SISTEM/ugui.c 

C_DEPS += \
./SISTEM/LED.d \
./SISTEM/SCI.d \
./SISTEM/buf.d \
./SISTEM/kbd.d \
./SISTEM/lcd.d \
./SISTEM/lcd_backlight.d \
./SISTEM/lcd_ili9341.d \
./SISTEM/periodic_services.d \
./SISTEM/timing_utils.d \
./SISTEM/ugui.d 

OBJS += \
./SISTEM/LED.o \
./SISTEM/SCI.o \
./SISTEM/buf.o \
./SISTEM/kbd.o \
./SISTEM/lcd.o \
./SISTEM/lcd_backlight.o \
./SISTEM/lcd_ili9341.o \
./SISTEM/periodic_services.o \
./SISTEM/timing_utils.o \
./SISTEM/ugui.o 


# Each subdirectory must supply rules for building sources it contributes
SISTEM/%.o SISTEM/%.su SISTEM/%.cyclo: ../SISTEM/%.c SISTEM/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G474xx -DUSE_FULL_LL_DRIVER -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I"C:/FAKS/2letnik/OME/crnijaka/BLEKĐEK" -I"C:/FAKS/2letnik/OME/crnijaka/BLEKĐEK/inklud" -I"C:/FAKS/2letnik/OME/crnijaka/SISTEM/INKLUD" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-SISTEM

clean-SISTEM:
	-$(RM) ./SISTEM/LED.cyclo ./SISTEM/LED.d ./SISTEM/LED.o ./SISTEM/LED.su ./SISTEM/SCI.cyclo ./SISTEM/SCI.d ./SISTEM/SCI.o ./SISTEM/SCI.su ./SISTEM/buf.cyclo ./SISTEM/buf.d ./SISTEM/buf.o ./SISTEM/buf.su ./SISTEM/kbd.cyclo ./SISTEM/kbd.d ./SISTEM/kbd.o ./SISTEM/kbd.su ./SISTEM/lcd.cyclo ./SISTEM/lcd.d ./SISTEM/lcd.o ./SISTEM/lcd.su ./SISTEM/lcd_backlight.cyclo ./SISTEM/lcd_backlight.d ./SISTEM/lcd_backlight.o ./SISTEM/lcd_backlight.su ./SISTEM/lcd_ili9341.cyclo ./SISTEM/lcd_ili9341.d ./SISTEM/lcd_ili9341.o ./SISTEM/lcd_ili9341.su ./SISTEM/periodic_services.cyclo ./SISTEM/periodic_services.d ./SISTEM/periodic_services.o ./SISTEM/periodic_services.su ./SISTEM/timing_utils.cyclo ./SISTEM/timing_utils.d ./SISTEM/timing_utils.o ./SISTEM/timing_utils.su ./SISTEM/ugui.cyclo ./SISTEM/ugui.d ./SISTEM/ugui.o ./SISTEM/ugui.su

.PHONY: clean-SISTEM

