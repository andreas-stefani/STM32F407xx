# STM32F407xx Drivers
**Andreas Stefani** - University of Cyprus, Department of Computer Science

## About
Bare-metal peripheral drivers for the STM32F407VGT6 (STM32F4 Discovery) built in C, developed as part of the course *Mastering Microcontroller and Embedded Driver Development*.   
Covers GPIO, SPI and I2C, written directly on the registers with no HAL.

## Drivers

| Driver | Polling | Interrupt | Description |
|---|---|---|---|
| GPIO | yes | yes | input, output, alternate function, pull-up/down, EXTI interrupts |
| SPI | yes | yes | 8/16 bit, hardware or software NSS |
| I2C | yes | yes | master only, standard and fast mode, repeated start |
| USART / UART | no | no | unfinished, not included yet |

## Folders

| Path | What it is |
|---|---|
| `drivers/inc/` | headers, `stm32f407xx.h` has the register map, clock macros and IRQ numbers |
| `drivers/src/` | driver code |
| `src/` | `main.c` (empty, write your program here) and syscalls |
| `startup/` | startup code and vector table |
| `linker/` | linker scripts |

## Dependencies

- `arm-none-eabi-gcc` and `arm-none-eabi-newlib`

## Compilation

```bash
make
```

With STM32CubeIDE, import the folder as an existing project.

## Usage

```c
GPIO_Handle_t led = {0};

led.pGPIOx = GPIOD;
led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;

GPIO_Init(&led);      // also enables the port clock
GPIO_WriteToOutputPin(GPIOD, GPIO_PIN_NO_12, GPIO_PIN_SET);
```

For I2C call `I2C_Init`, then `I2C_PeripheralControl(I2Cx, ENABLE)`, then `I2C_ACKManage` if you receive data, as the hardware clears ACK while the peripheral is off.

## Testing

The drivers were tested with small GPIO, SPI and I2C programs (not included) on a simulated STM32F4 Discovery in [Renode](https://renode.io), with simulated Arduinos for SPI and I2C. They were also checked on a PC against fake registers. This does not cover real timing, I2C bus speed, NSS output or the SYSCFG port selection.

## Limitations

- I2C clock calculation supports HSI and HSE (8 MHz), not PLL
- No I2C slave mode, and SPI slave mode is not tested
- I2C interrupt mode has no "finished" callback, check `TxRxState == I2C_READY`
- SPI interrupt mode does not handle MODF, CRC or frame errors
- Polling functions have no timeout
