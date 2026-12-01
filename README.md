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
| `Src/` | test programs |
| `Startup/` | startup code and vector table |

## Test programs

| Program | What it does | Pins |
|---|---|---|
| `GPIO/001_LED_PP_OD` | blinks an LED (open-drain) | PD13 |
| `GPIO/002_LED_BTN` | on-board button toggles an LED | PA0, PD12 |
| `GPIO/003_LED_BTN_EXT` | external button toggles an external LED | PB12, PA8 |
| `GPIO/004_BTN_INTERUPT` | external button toggles an LED with an interrupt | PD5, PD12 |
| `SPI/001_SPI_TX_TEST` | sends a string | PB13, PB15 |
| `SPI/002_SPI_TXONLY_ARDUINO` | sends a string to an Arduino | PB12, PB13, PB15 |
| `SPI/003_SPI_CMD_HANDLING` | sends commands to an Arduino and reads the answers | PB12 - PB15 |
| `I2C/001_MASTER_TX_TESTING` | sends data to an Arduino (0x68) | PB6, PB7 |
| `I2C/002_MASTER_RX_TESTING` | reads a string from an Arduino and prints it | PB6, PB7 |

The Arduino programs wait for the on-board button (PA0). The Arduino is 5V and the STM32 is 3.3V, so use a level shifter. The Arduino sketches are from the course and are not included.

## Dependencies

- `arm-none-eabi-gcc` and `arm-none-eabi-newlib`

## Compilation

```bash
make
```

Or only one program:

```bash
make build/GPIO/001_LED_PP_OD.elf
```

With STM32CubeIDE, import the folder as an existing project and copy the test you want into `Src/main.c`.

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

All the test programs run on a simulated STM32F4 Discovery in [Renode](https://renode.io), with simulated Arduinos for SPI and I2C. The drivers were also checked on a PC against fake registers. This does not cover real timing, I2C bus speed, NSS output or the SYSCFG port selection.

## Limitations

- I2C clock calculation supports HSI and HSE (8 MHz), not PLL
- No I2C slave mode, and SPI slave mode is not tested
- I2C interrupt mode has no "finished" callback, check `TxRxState == I2C_READY`
- SPI interrupt mode does not handle MODF, CRC or frame errors
- Polling functions have no timeout
- `I2C/002_MASTER_RX_TESTING` prints through semihosting, so it needs a debugger
