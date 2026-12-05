TARGET      := stm32l031k6_blink
BUILD_DIR   := build
SHELL := cmd.exe

ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
    RM    = rmdir /s /q
else
    MKDIR = mkdir -p $(dir $@)
    RM    = rm -rf
endif

# Toolchain
PREFIX      := C:\arm-none-eabi-gnu-toolchain\bin\arm-none-eabi-
CC          := $(PREFIX)gcc
OBJCOPY     := $(PREFIX)objcopy
SIZE        := $(PREFIX)size

# MCU & Bare-metal Flags (STM32L031K6 = Cortex-M0+)
MCU_FLAGS   := -mcpu=cortex-m0plus -mthumb
C_DEFS      := -DSTM32L031K6
C_INCLUDES  := -Iinc

C_FLAGS     := $(MCU_FLAGS) $(C_DEFS) $(C_INCLUDES) \
               -O2 -g3 -Wall -Wextra -Werror \
               -ffreestanding -fdata-sections -ffunction-sections \
               -MMD -MP

LDSCRIPT    := linker/stm32l031k6.ld
LD_FLAGS    := $(MCU_FLAGS) -T$(LDSCRIPT) -nostdlib \
               -Wl,--gc-sections \
               -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

# Sources & Objects
SRCS        := $(wildcard src/*.c)
OBJS        := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS        := $(OBJS:.o=.d)

.PHONY: all bin hex size clean

all: $(BUILD_DIR)/$(TARGET).elf bin hex size

$(BUILD_DIR)/%.o: src/%.c
	@$(MKDIR)
	$(CC) $(C_FLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(OBJS) $(LD_FLAGS) -o $@

bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $(BUILD_DIR)/$(TARGET).bin

hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $(BUILD_DIR)/$(TARGET).hex

size: $(BUILD_DIR)/$(TARGET).elf
	$(SIZE) $<

$(BUILD_DIR):
	@mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)