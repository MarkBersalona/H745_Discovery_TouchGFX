################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
F:/400_Cellular/Projects/H745_Discovery_TouchGFX/Drivers/BSP/Components/mt25tl01g/mt25tl01g.c \
F:/400_Cellular/Projects/H745_Discovery_TouchGFX/Drivers/BSP/Components/mt48lc4m32b2/mt48lc4m32b2.c 

C_DEPS += \
./Drivers/BSP/Components/mt25tl01g.d \
./Drivers/BSP/Components/mt48lc4m32b2.d 

OBJS += \
./Drivers/BSP/Components/mt25tl01g.o \
./Drivers/BSP/Components/mt48lc4m32b2.o 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/Components/mt25tl01g.o: F:/400_Cellular/Projects/H745_Discovery_TouchGFX/Drivers/BSP/Components/mt25tl01g/mt25tl01g.c Drivers/BSP/Components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g -DDEBUG -DZW_CONTROLLER -DCORE_CM7 -DUSE_HAL_DRIVER -DSTM32H745xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -DWOLFSSL_USER_SETTINGS -c -I../../../CM7/Core/Inc -I../../../CM7/Core/Coldfire -I../../../CM7/TouchGFX/App -I../../../CM7/TouchGFX/target/generated -I../../../CM7/TouchGFX/target -I../../../Drivers/BSP/Components/Common -I../../../Drivers/BSP/STM32H745I-DISCO -I../../../Utilities/JPEG -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../CM7/../../CM7/Middlewares/ST/touchgfx/framework/include -I../../CM7/../../CM7/TouchGFX/generated/fonts/include -I../../CM7/../../CM7/TouchGFX/generated/gui_generated/include -I../../CM7/../../CM7/TouchGFX/generated/images/include -I../../CM7/../../CM7/TouchGFX/generated/texts/include -I../../CM7/../../CM7/TouchGFX/generated/videos/include -I../../CM7/../../CM7/TouchGFX/gui/include -I../../../CM7/FATFS/Target -I../../../CM7/FATFS/App -I../../../Middlewares/Third_Party/FatFs/src -I../../../CM7/wolfssl -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl/wolfcrypt -I../../../CM7/wolfSSL -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl/ -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/BSP/Components/mt48lc4m32b2.o: F:/400_Cellular/Projects/H745_Discovery_TouchGFX/Drivers/BSP/Components/mt48lc4m32b2/mt48lc4m32b2.c Drivers/BSP/Components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g -DDEBUG -DZW_CONTROLLER -DCORE_CM7 -DUSE_HAL_DRIVER -DSTM32H745xx -DUSE_PWR_DIRECT_SMPS_SUPPLY -DWOLFSSL_USER_SETTINGS -c -I../../../CM7/Core/Inc -I../../../CM7/Core/Coldfire -I../../../CM7/TouchGFX/App -I../../../CM7/TouchGFX/target/generated -I../../../CM7/TouchGFX/target -I../../../Drivers/BSP/Components/Common -I../../../Drivers/BSP/STM32H745I-DISCO -I../../../Utilities/JPEG -I../../../Drivers/STM32H7xx_HAL_Driver/Inc -I../../../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../../../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../../../Drivers/CMSIS/Include -I../../CM7/../../CM7/Middlewares/ST/touchgfx/framework/include -I../../CM7/../../CM7/TouchGFX/generated/fonts/include -I../../CM7/../../CM7/TouchGFX/generated/gui_generated/include -I../../CM7/../../CM7/TouchGFX/generated/images/include -I../../CM7/../../CM7/TouchGFX/generated/texts/include -I../../CM7/../../CM7/TouchGFX/generated/videos/include -I../../CM7/../../CM7/TouchGFX/gui/include -I../../../CM7/FATFS/Target -I../../../CM7/FATFS/App -I../../../Middlewares/Third_Party/FatFs/src -I../../../CM7/wolfssl -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl/wolfcrypt -I../../../CM7/wolfSSL -I../../../Middlewares/Third_Party/wolfSSL_wolfSSL_wolfSSL/wolfssl/ -Os -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-Components

clean-Drivers-2f-BSP-2f-Components:
	-$(RM) ./Drivers/BSP/Components/mt25tl01g.cyclo ./Drivers/BSP/Components/mt25tl01g.d ./Drivers/BSP/Components/mt25tl01g.o ./Drivers/BSP/Components/mt25tl01g.su ./Drivers/BSP/Components/mt48lc4m32b2.cyclo ./Drivers/BSP/Components/mt48lc4m32b2.d ./Drivers/BSP/Components/mt48lc4m32b2.o ./Drivers/BSP/Components/mt48lc4m32b2.su

.PHONY: clean-Drivers-2f-BSP-2f-Components

