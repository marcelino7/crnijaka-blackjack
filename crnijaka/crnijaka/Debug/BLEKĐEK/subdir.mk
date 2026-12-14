################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../BLEKĐEK/grafika.c \
../BLEKĐEK/igrca.c \
../BLEKĐEK/karte.c \
../BLEKĐEK/karte_slike.c \
../BLEKĐEK/karte_ugui.c \
../BLEKĐEK/mata.c \
../BLEKĐEK/objekti.c \
../BLEKĐEK/ostali_demoti.c \
../BLEKĐEK/test.c 

C_DEPS += \
./BLEKĐEK/grafika.d \
./BLEKĐEK/igrca.d \
./BLEKĐEK/karte.d \
./BLEKĐEK/karte_slike.d \
./BLEKĐEK/karte_ugui.d \
./BLEKĐEK/mata.d \
./BLEKĐEK/objekti.d \
./BLEKĐEK/ostali_demoti.d \
./BLEKĐEK/test.d 

OBJS += \
./BLEKĐEK/grafika.o \
./BLEKĐEK/igrca.o \
./BLEKĐEK/karte.o \
./BLEKĐEK/karte_slike.o \
./BLEKĐEK/karte_ugui.o \
./BLEKĐEK/mata.o \
./BLEKĐEK/objekti.o \
./BLEKĐEK/ostali_demoti.o \
./BLEKĐEK/test.o 


# Each subdirectory must supply rules for building sources it contributes
BLEKĐEK/%.o BLEKĐEK/%.su BLEKĐEK/%.cyclo: ../BLEKĐEK/%.c BLEKĐEK/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32G474xx -DUSE_FULL_LL_DRIVER -c -I../Core/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc -I../Drivers/STM32G4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32G4xx/Include -I../Drivers/CMSIS/Include -I"C:/FAKS/2letnik/OME/crnijaka/BLEKĐEK" -I"C:/FAKS/2letnik/OME/crnijaka/BLEKĐEK/inklud" -I"C:/FAKS/2letnik/OME/crnijaka/SISTEM/INKLUD" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-BLEK-110-EK

clean-BLEK-110-EK:
	-$(RM) ./BLEKĐEK/grafika.cyclo ./BLEKĐEK/grafika.d ./BLEKĐEK/grafika.o ./BLEKĐEK/grafika.su ./BLEKĐEK/igrca.cyclo ./BLEKĐEK/igrca.d ./BLEKĐEK/igrca.o ./BLEKĐEK/igrca.su ./BLEKĐEK/karte.cyclo ./BLEKĐEK/karte.d ./BLEKĐEK/karte.o ./BLEKĐEK/karte.su ./BLEKĐEK/karte_slike.cyclo ./BLEKĐEK/karte_slike.d ./BLEKĐEK/karte_slike.o ./BLEKĐEK/karte_slike.su ./BLEKĐEK/karte_ugui.cyclo ./BLEKĐEK/karte_ugui.d ./BLEKĐEK/karte_ugui.o ./BLEKĐEK/karte_ugui.su ./BLEKĐEK/mata.cyclo ./BLEKĐEK/mata.d ./BLEKĐEK/mata.o ./BLEKĐEK/mata.su ./BLEKĐEK/objekti.cyclo ./BLEKĐEK/objekti.d ./BLEKĐEK/objekti.o ./BLEKĐEK/objekti.su ./BLEKĐEK/ostali_demoti.cyclo ./BLEKĐEK/ostali_demoti.d ./BLEKĐEK/ostali_demoti.o ./BLEKĐEK/ostali_demoti.su ./BLEKĐEK/test.cyclo ./BLEKĐEK/test.d ./BLEKĐEK/test.o ./BLEKĐEK/test.su

.PHONY: clean-BLEK-110-EK

