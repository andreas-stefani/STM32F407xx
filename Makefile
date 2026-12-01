# make          -> build src/main.c with the drivers
# make clean
CC      = arm-none-eabi-gcc
MCU     = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = $(MCU) -std=gnu11 -g3 -O0 -Wall -ffunction-sections -fdata-sections -Idrivers/inc --specs=nano.specs
LDFLAGS = $(MCU) -T linker/STM32F407VGTX_FLASH.ld -Wl,--gc-sections -static

SOURCES = $(wildcard src/*.c) $(wildcard drivers/src/*.c) startup/startup_stm32f407vgtx.s
HEADERS = $(wildcard drivers/inc/*.h)

build/main.elf: $(SOURCES) $(HEADERS)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

clean:
	rm -rf build

.PHONY: clean
