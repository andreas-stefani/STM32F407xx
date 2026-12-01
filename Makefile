# make                                  -> build every test program
# make build/GPIO/001_LED_PP_OD.elf     -> build only one
# make clean
CC      = arm-none-eabi-gcc
MCU     = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = $(MCU) -std=gnu11 -g3 -O0 -Wall -ffunction-sections -fdata-sections -Idrivers/inc --specs=nano.specs
LDFLAGS = $(MCU) -T STM32F407VGTX_FLASH.ld -Wl,--gc-sections -static

DRIVERS = $(wildcard drivers/src/*.c)
HEADERS = $(wildcard drivers/inc/*.h)
STARTUP = Startup/startup_stm32f407vgtx.s
TESTS   = $(wildcard Src/GPIO/*.c Src/SPI/*.c Src/I2C/*.c)
ELFS    = $(TESTS:Src/%.c=build/%.elf) build/main.elf

all: $(ELFS)

# this test prints through the debugger (semihosting), so it uses rdimon and not syscalls.c
build/I2C/002_MASTER_RX_TESTING.elf: SYS = --specs=rdimon.specs
SYS = Src/syscalls.c

build/%.elf: Src/%.c $(DRIVERS) $(HEADERS) $(STARTUP) Src/syscalls.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< $(DRIVERS) $(STARTUP) $(SYS) $(LDFLAGS) -o $@

clean:
	rm -rf build

.PHONY: all clean
