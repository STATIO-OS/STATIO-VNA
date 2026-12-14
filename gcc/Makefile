# NanoVNA-F firmware with STATIO VNA, GCC build for the DeepVNA 101 (HW3.2)
# bootloader layout: application at 0x08010000.
CUBE  ?= ../../STM32CubeF1
STATIO ?= ../statio
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE = $(PREFIX)size
BUILD = build
TARGET = statio-vna

HAL = $(CUBE)/Drivers/STM32F1xx_HAL_Driver/Src
MW  = $(CUBE)/Middlewares
RTOS = $(MW)/Third_Party/FreeRTOS/Source

C_SOURCES = \
  $(wildcard ../Src/*.c) \
  $(filter-out ../Usr/cli_sample.c, $(wildcard ../Usr/*.c)) \
  ../FreeRTOS-Plus-CLI/FreeRTOS_CLI.c \
  $(addprefix $(HAL)/stm32f1xx_, hal.c hal_adc.c hal_adc_ex.c hal_cortex.c hal_dac.c hal_dac_ex.c hal_dma.c \
     hal_flash.c hal_flash_ex.c hal_gpio.c hal_gpio_ex.c hal_i2s.c hal_pcd.c hal_pcd_ex.c hal_pwr.c hal_rcc.c \
     hal_rcc_ex.c hal_spi.c hal_sram.c hal_tim.c hal_tim_ex.c ll_fsmc.c ll_usb.c) \
  $(MW)/ST/STM32_USB_Device_Library/Class/CDC/Src/usbd_cdc.c \
  $(addprefix $(MW)/ST/STM32_USB_Device_Library/Core/Src/, usbd_core.c usbd_ctlreq.c usbd_ioreq.c) \
  $(addprefix $(MW)/Third_Party/FatFs/src/, diskio.c ff.c ff_gen_drv.c option/ccsbcs.c option/syscall.c) \
  $(RTOS)/CMSIS_RTOS/cmsis_os.c $(addprefix $(RTOS)/, croutine.c event_groups.c list.c queue.c tasks.c timers.c) \
  $(RTOS)/portable/MemMang/heap_4.c $(RTOS)/portable/GCC/ARM_CM3/port.c \
  $(STATIO_SRC)

STATIO_SRC ?= $(wildcard $(STATIO)/src/sv_*.c) \
  $(STATIO)/port/nanovna_f/sv_port_nanovna_f.c \
  $(STATIO)/port/nanovna_f/sv_knob_deepvna.c \
  $(STATIO)/port/nanovna_f/sv_glue_nanovna_f.c
STATIO_INC ?= -I$(STATIO)/src
EXTRA_DEFS ?= -DSV_TILE_BUFFER=lcd_buffer -DSV_MAX_POINTS=101

ASM_SOURCES = startup_stm32f103xe.s

INCLUDES = -I../Inc -I../Usr -I../FreeRTOS-Plus-CLI \
  -I$(CUBE)/Drivers/STM32F1xx_HAL_Driver/Inc -I$(CUBE)/Drivers/STM32F1xx_HAL_Driver/Inc/Legacy \
  -I$(CUBE)/Drivers/CMSIS/Device/ST/STM32F1xx/Include -I$(CUBE)/Drivers/CMSIS/Include \
  -I$(MW)/ST/STM32_USB_Device_Library/Core/Inc -I$(MW)/ST/STM32_USB_Device_Library/Class/CDC/Inc \
  -I$(MW)/Third_Party/FatFs/src -I$(MW)/Third_Party/FatFs/src/drivers \
  -I$(RTOS)/include -I$(RTOS)/CMSIS_RTOS -I$(RTOS)/portable/GCC/ARM_CM3 $(STATIO_INC)

MCU = -mcpu=cortex-m3 -mthumb
DEFS = -DUSE_HAL_DRIVER -DSTM32F103xE $(EXTRA_DEFS)
CFLAGS = $(MCU) $(DEFS) $(INCLUDES) -Os -g -std=gnu11 -ffunction-sections -fdata-sections -fno-common \
  -Wall -Wno-unused-variable -Wno-unused-function -Wno-unused-but-set-variable -Wno-pointer-sign -Wno-missing-braces
LDFLAGS = $(MCU) -specs=nano.specs -specs=nosys.specs -T stm32f103xe_app.ld -Wl,--gc-sections -Wl,-Map=$(BUILD)/$(TARGET).map -u _printf_float -lm

OBJS = $(addprefix $(BUILD)/, $(notdir $(C_SOURCES:.c=.o)) $(notdir $(ASM_SOURCES:.s=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))
vpath %.s .

all: $(BUILD)/$(TARGET).elf $(BUILD)/update.bin

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) -c $(CFLAGS) $< -o $@
$(BUILD)/%.o: %.s | $(BUILD)
	$(CC) -c $(MCU) $< -o $@
$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@
$(BUILD)/update.bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@
$(BUILD):
	mkdir -p $@
clean:
	rm -rf $(BUILD)
.PHONY: all clean
