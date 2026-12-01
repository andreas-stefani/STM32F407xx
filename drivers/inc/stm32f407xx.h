/*
 * stm32f407xx.h
 *
 *  Created on: Aug 13, 2026
 *      Author: Andreas Stefani
 */

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stdint.h>
#include <stddef.h>
#define __vo volatile

/* ===== Processor Specific Register Addresses ===== */
// NVIC =  Nested Vectored Interrupt Controller
#define NVIC_ISER0								( (__vo uint32_t *)0xE000E100 )			/**< Interrupt Set-Enable Register 0 */
#define NVIC_ISER1								( (__vo uint32_t *)0xE000E104 )			/**< Interrupt Set-Enable Register 1 */
#define NVIC_ISER2								( (__vo uint32_t *)0xE000E108 )			/**< Interrupt Set-Enable Register 2 */
#define NVIC_ISER3								( (__vo uint32_t *)0xE000E10C )			/**< Interrupt Set-Enable Register 3 */

#define NVIC_ICER0								( (__vo uint32_t *)0xE000E180 )			/**< Interrupt Clear-Enable Register 0 */
#define NVIC_ICER1								( (__vo uint32_t *)0xE000E184 )			/**< Interrupt Clear-Enable Register 1 */
#define NVIC_ICER2								( (__vo uint32_t *)0xE000E188 )			/**< Interrupt Clear-Enable Register 2 */
#define NVIC_ICER3								( (__vo uint32_t *)0xE000E18C )			/**< Interrupt Clear-Enable Register 3 */

#define NVIC_PR_BASE_ADDR						( (__vo uint32_t *)0xE000E400 )			/**< Base address of PR */
#define NO_PR_BITS_IMPLEMENTED					4										/**< Number of bits implemented in Priority Register */

/* ===== Base Addresses of Flash & SRAM memories ===== */
#define FLASH_BASEADDR 							0x08000000U 							/**< Base address of Flash (Main) memory */
#define SRAM1_BASEADDR 							0x20000000U 							/**< Base address of SRAM1 memory */
#define SRAM2_BASEADDR							0x2001C000U				 				/**< Base address of SRAM2 memory */
#define ROM_BASEADDR							0x1FFF0000U 							/**< Base address of ROM (System) memory */
#define SRAM 									SRAM1_BASEADDR			 				/**< Base address of SRAM memory */

/* ===== Base Addresses of AHBx and APBx Buss Peripherals ===== */
#define PERIPH_BASEADDR							0x40000000U								/**< Base address of peripheral memory */
#define APB1_PERIPH_BASEADDR					PERIPH_BASEADDR							/**< Base address of APB1 (Advanced Peripheral Bus 1) */
#define APB2_PERIPH_BASEADDR					0x40010000U								/**< Base address of APB2 (Advanced Peripheral Bus 2)*/
#define AHB1_PERIPH_BASEADDR					0x40020000U								/**< Base address of AHB1 (Advanced High-speed Bus 1) */
#define AHB2_PERIPH_BASEADDR					0x50000000U								/**< Base address of AHB2 (Advanced High-speed Bus 2)*/

/* ===== Base Addresses or peripherals hanging from the AHB1 bus ===== */
#define GPIOA_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x0000)			/**< Base address of GPIO port A (General Purpose Input Output) */
#define GPIOB_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x0400)			/**< Base address of GPIO port B (General Purpose Input Output) */
#define GPIOC_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x0800)			/**< Base address of GPIO port C (General Purpose Input Output) */
#define GPIOD_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x0C00)			/**< Base address of GPIO port D (General Purpose Input Output) */
#define GPIOE_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x1000)			/**< Base address of GPIO port E (General Purpose Input Output) */
#define GPIOF_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x1400)			/**< Base address of GPIO port F (General Purpose Input Output) */
#define GPIOG_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x1800)			/**< Base address of GPIO port G (General Purpose Input Output) */
#define GPIOH_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x1C00)			/**< Base address of GPIO port H (General Purpose Input Output) */
#define GPIOI_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x2000)			/**< Base address of GPIO port I (General Purpose Input Output) */

#define RCC_BASEADDR							(AHB1_PERIPH_BASEADDR + 0x3800)			/**< Base address of RCC (Reset and Clock Control) */

/* ===== Base Addresses of peripherals hanging from the APB1 bus ===== */
#define SPI2_BASEADDR							(APB1_PERIPH_BASEADDR + 0x3800)			/**< Base address of SPI port 2 (Serial Peripheral Interface) */
#define SPI3_BASEADDR							(APB1_PERIPH_BASEADDR + 0x3C00)			/**< Base address of SPI port 3 (Serial Peripheral Interface) */

#define USART2_BASEADDR							(APB1_PERIPH_BASEADDR + 0x4400)			/**< Base address of USART port 2 (Universal Synchronous Asynchronous Receiver-Transmitter) */
#define USART3_BASEADDR							(APB1_PERIPH_BASEADDR + 0x4800)			/**< Base address of USART port 3 (Universal Synchronous Asynchronous Receiver-Transmitter) */
#define UART4_BASEADDR							(APB1_PERIPH_BASEADDR + 0x4C00)			/**< Base address of UART port 4 (Universal Asynchronous Receiver-Transmitter) */
#define UART5_BASEADDR							(APB1_PERIPH_BASEADDR + 0x5000)			/**< Base address of UART port 5 (Universal Asynchronous Receiver-Transmitter) */

#define I2C1_BASEADDR							(APB1_PERIPH_BASEADDR + 0x5400)			/**< Base address of I2C port 1 (Inter-Integrated Circuit) */
#define I2C2_BASEADDR							(APB1_PERIPH_BASEADDR + 0x5800)			/**< Base address of I2C port 2 (Inter-Integrated Circuit) */
#define I2C3_BASEADDR							(APB1_PERIPH_BASEADDR + 0x5C00)			/**< Base address of I2C port 3 (Inter-Integrated Circuit) */

/* ===== Base Addresses of peripherals hanging from the APB2 bus ===== */
#define USART1_BASEADDR							(APB2_PERIPH_BASEADDR + 0x1000)			/**< Base address of USART port 1 (Universal Synchronous Asynchronous Receiver-Transmitter) */
#define USART6_BASEADDR							(APB2_PERIPH_BASEADDR + 0x1400)			/**< Base address of USART port 6 (Universal Synchronous Asynchronous Receiver-Transmitter) */

#define SPI1_BASEADDR							(APB2_PERIPH_BASEADDR + 0x3000)			/**< Base address of SPI port 1 (Serial Peripheral Interface) */

#define SYSCFG_BASEADDR							(APB2_PERIPH_BASEADDR + 0x3800)			/**< Base address of SYSCONFIG port (System Configuration Controller) */

#define EXTI_BASEADDR							(APB2_PERIPH_BASEADDR + 0x3C00)			/**< Base address of EXTI port (Extended Interrupts and Event Controller) */

/* ===== Peripheral Register Definition Structures ===== */
typedef struct
{
	__vo uint32_t MODER;																/**< GPIO port mode register, 							Offset: 0x00 */
	__vo uint32_t OTYPER;																/**< GPIO port output type register, 					Offset: 0x04 */
	__vo uint32_t OSPEEDR;																/**< GPIO port output speed register, 					Offset: 0x08 */
	__vo uint32_t PUPDR;																/**< GPIO port pull-up/pull-down register, 				Offset: 0x0C */
	__vo uint32_t IDR;																	/**< GPIO port input data register, 					Offset: 0x10 */
	__vo uint32_t ODR;																	/**< GPIO port output data register,					Offset: 0x14 */
	__vo uint32_t BSRR;																	/**< GPIO port bit set/reset register, 					Offset: 0x18 */
	__vo uint32_t LCKR; 																/**< GPIO port configuration lock register, 			Offset: 0x1C */
	__vo uint32_t AFR[2];																/**< GPIO alternate function low(0)/high(1) register,	Offset: 0x20-0x24 */
}GPIO_RegDef_t;

typedef struct
{
	__vo uint32_t CR;																	/**< RCC clock control register,						Offset: 0x00 */
	__vo uint32_t PLLCFGR;																/**< RCC PLL configuration register,					Offset: 0x04 */
	__vo uint32_t CFGR;																	/**< RCC clock configuration register,					Offset: 0x08 */
	__vo uint32_t CIR;																	/**< RCC clock interrupt register, 						Offset: 0x0C */

	__vo uint32_t AHB1RSTR;																/**< RCC AHB1 peripheral reset register,				Offset: 0x10 */
	__vo uint32_t AHB2RSTR;																/**< RCC AHB2 peripheral reset register,				Offset: 0x14 */
	__vo uint32_t AHB3RSTR;																/**< RCC AHB3 peripheral reset register,				Offset: 0x18 */

	uint32_t      RESERVED_0;															/**< reserved,											Offset: 0x1C */

	__vo uint32_t APB1RSTR; 															/**< RCC APB1 peripheral reset register,	 			Offset: 0x20 */
	__vo uint32_t APB2RSTR;																/**< RCC APB2 peripheral reset register,	 			Offset: 0x24 */

	uint32_t      RESERVED_12[2];														/**< reserved,											Offset: 0x28-0x2C */

	__vo uint32_t AHB1ENR;																/**< RCC AHB1 peripheral clock register,				Offset: 0x30 */
	__vo uint32_t AHB2ENR;																/**< RCC AHB2 peripheral clock register,				Offset: 0x34 */
	__vo uint32_t AHB3ENR;																/**< RCC AHB3 peripheral clock register,				Offset: 0x38 */

	uint32_t      RESERVED_3;															/**< reserved,											Offset: 0x3C */

	__vo uint32_t APB1ENR;																/**< RCC APB1 peripheral clock register,				Offset: 0x40 */
	__vo uint32_t APB2ENR;																/**< RCC APB2 peripheral clock register,				Offset: 0x44 */

	uint32_t      RESERVED_45[2];														/**< reserved,											Offset: 0x48-0x4C */

	__vo uint32_t AHB1LPENR;															/**< RCC AHB1 peripheral clock enable in low power mode register, Offset: 0x50 */
	__vo uint32_t AHB2LPENR;															/**< RCC AHB2 peripheral clock enable in low power mode register, Offset: 0x54 */
	__vo uint32_t AHB3LPENR;															/**< RCC AHB3 peripheral clock enable in low power mode register, Offset: 0x58 */

	uint32_t      RESERVED_6;															/**< reserved,											Offset: 0x5C */

	__vo uint32_t APB1LPENR; 															/**< RCC APB1 peripheral clock enable in low power mode register, Offset: 0x60 */
	__vo uint32_t APB2LPENR;															/**< RCC APB2 peripheral clock enable in low power mode register, Offset: 0x64 */

	uint32_t      RESERVED_78[2];														/**< reserved,											Offset: 0x68-0x6C */

	__vo uint32_t BDCR;																	/**< RCC Backup domain control register,				Offset: 0x70 */
	__vo uint32_t CSR;																	/**< RCC clock control & status register,				Offset: 0x74 */

	uint32_t      RESERVED_9A[2];														/**< reserved,											Offset: 0x78-0x7C */

	__vo uint32_t SSCGR;																/**< RCC spread spectrum clock generation register,		Offset: 0x80 */
	__vo uint32_t PLLI2SCFGR; 															/**< RCC PLLI2S configuration register,		 			Offset: 0x84 */
}RCC_RegDef_t;

typedef struct
{
	__vo uint32_t IMR;																	/**< EXTI Interrupt mask register, 			 			Offset: 0x00 */
	__vo uint32_t EMR;																	/**< EXTI Event mask register, 				 			Offset: 0x04 */
	__vo uint32_t RTSR;																	/**< EXTI Rising trigger selection, 		 			Offset: 0x08 */
	__vo uint32_t FTSR;																	/**< EXTI Falling trigger selection register, 			Offset: 0x0C */
	__vo uint32_t SWIER;																/**< EXTI Software interrupt event register,		 	Offset: 0x10 */
	__vo uint32_t PR;																	/**< EXTI Pending register,		 			 			Offset: 0x14 */
}EXTI_RegDef_t;

typedef struct
{
	__vo uint32_t MEMRMP;																/**< SYSCFG memory remap register,		 			 	Offset: 0x00 */
	__vo uint32_t PMC;																	/**< SYSCFG peripheral mode configuration register, 	Offset: 0x04 */
	__vo uint32_t EXTICR[4];															/**< SYSCFG external interrupt configuration register 1-4, Offset: 0x08-0x14 */

	uint32_t RESERVED_BC[2];															/**< reserved,											Offset: 0x18-0x1C */

	__vo uint32_t CMPCR;																/**< SYSCFG compensation cell control register,	 		Offset: 0x20 */
}SYSCFG_RegDef_t;

typedef struct
{
	__vo uint32_t CR1;																	/**< SPI control register 1,	 			 			Offset: 0x00 */
	__vo uint32_t CR2;																	/**< SPI control register 2,	 			 			Offset: 0x04 */
	__vo uint32_t SR;																	/**< SPI status register,				 			 	Offset: 0x08 */
	__vo uint32_t DR;																	/**< SPI data register,					 			 	Offset: 0x0C */
	__vo uint32_t CRCPR;																/**< SPI CRC polynomial register,		 			 	Offset: 0x10 */
	__vo uint32_t RXCRCR;																/**< SPI RX CRC register,					 		 	Offset: 0x14 */
	__vo uint32_t TXCRCR;																/**< SOI TX CRC register,					 		 	Offset: 0x18 */
	__vo uint32_t I2SCFGR;																/**< SPI_I2S configuration register,	 			 	Offset: 0x1C */
	__vo uint32_t I2SPR;																/**< SPI_I2S prescaler register,	 					Offset: 0x20 */
}SPI_RegDef_t;

typedef struct
{
	__vo uint32_t CR1;																	/**< I2C control register 1,	 			 			Offset: 0x00 */	
	__vo uint32_t CR2;																	/**< I2C control register 2,	 			 			Offset: 0x04 */	
	__vo uint32_t OAR1;																	/**< I2C own address register 1,			 			Offset: 0x08 */	
	__vo uint32_t OAR2;																	/**< I2C own address register 2, 			 			Offset: 0x0C */	
	__vo uint32_t DR;																	/**< I2C data register,			 			 			Offset: 0x10 */	
	__vo uint32_t SR1;																	/**< I2C status register 1,	 				 			Offset: 0x14 */	
	__vo uint32_t SR2;																	/**< I2C status register 2,	 				 			Offset: 0x18 */	
	__vo uint32_t CCR;																	/**< I2C clock control register, 			 			Offset: 0x1C */	
	__vo uint32_t TRISE;																/**< I2C TRISE register,		 			 			Offset: 0x20 */	
	__vo uint32_t FLTR;																	/**< I2C FLTR register,			 			 			Offset: 0x24 */	

}I2C_RegDef_t;


#define GPIOA 									((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB 									((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC 									((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD 									((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE									((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOF									((GPIO_RegDef_t *)GPIOF_BASEADDR)
#define GPIOG									((GPIO_RegDef_t *)GPIOG_BASEADDR)
#define GPIOH									((GPIO_RegDef_t *)GPIOH_BASEADDR)
#define GPIOI									((GPIO_RegDef_t *)GPIOI_BASEADDR)

#define RCC										((RCC_RegDef_t *)RCC_BASEADDR)

#define EXTI 									((EXTI_RegDef_t *)EXTI_BASEADDR)

#define	SYSCFG									((SYSCFG_RegDef_t *)SYSCFG_BASEADDR)

#define SPI1									((SPI_RegDef_t *)SPI1_BASEADDR)
#define SPI2									((SPI_RegDef_t *)SPI2_BASEADDR)
#define SPI3									((SPI_RegDef_t *)SPI3_BASEADDR)

#define I2C1									((I2C_RegDef_t *)I2C1_BASEADDR)
#define I2C2									((I2C_RegDef_t *)I2C2_BASEADDR)
#define I2C3									((I2C_RegDef_t *)I2C3_BASEADDR)

/* ===== Peripheral Clock Enable/Disable Macros ===== */

/* ====== Clock Enable & Disable Macros for GPIOx peripherals ===== */
#define GPIOA_PCLK_EN()							( RCC->AHB1ENR |= (1 << 0) )
#define GPIOB_PCLK_EN()							( RCC->AHB1ENR |= (1 << 1) )
#define GPIOC_PCLK_EN()							( RCC->AHB1ENR |= (1 << 2) )
#define GPIOD_PCLK_EN()							( RCC->AHB1ENR |= (1 << 3) )
#define GPIOE_PCLK_EN()							( RCC->AHB1ENR |= (1 << 4) )
#define GPIOF_PCLK_EN()							( RCC->AHB1ENR |= (1 << 5) )
#define GPIOG_PCLK_EN()							( RCC->AHB1ENR |= (1 << 6) )
#define GPIOH_PCLK_EN()							( RCC->AHB1ENR |= (1 << 7) )
#define GPIOI_PCLK_EN()							( RCC->AHB1ENR |= (1 << 8) )

#define GPIOA_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 0) )
#define GPIOB_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 1) )
#define GPIOC_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 2) )
#define GPIOD_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 3) )
#define GPIOE_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 4) )
#define GPIOF_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 5) )
#define GPIOG_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 6) )
#define GPIOH_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 7) )
#define GPIOI_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 8) )

/* ====== Clock Enable & Disable Macros for I2Cx peripherals ===== */
#define I2C1_PCLK_EN()							( RCC->APB1ENR |= (1 << 21) )
#define I2C2_PCLK_EN()							( RCC->APB1ENR |= (1 << 22) )
#define I2C3_PCLK_EN()							( RCC->APB1ENR |= (1 << 23) )

#define I2C1_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 21) )
#define I2C2_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 22) )
#define I2C3_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 23) )

/* ====== Clock Enable & Disable Macros for SPIx peripherals ===== */
#define SPI1_PCLK_EN()							( RCC->APB2ENR |= (1 << 12) )
#define SPI2_PCLK_EN()							( RCC->APB1ENR |= (1 << 14) )
#define SPI3_PCLK_EN()							( RCC->APB1ENR |= (1 << 15) )

#define SPI1_PCLK_DI()							( RCC->APB2ENR &= ~(1 << 12) )
#define SPI2_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 14) )
#define SPI3_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 15) )

/* ====== Clock Enable & Disable Macros for USARTx peripherals ===== */
#define USART1_PCLK_EN()						( RCC->APB2ENR |= (1 << 4) )
#define USART2_PCLK_EN() 						( RCC->APB1ENR |= (1 << 17) )
#define USART3_PCLK_EN() 						( RCC->APB1ENR |= (1 << 18) )
#define USART6_PCLK_EN()						( RCC->APB2ENR |= (1 << 5) )

#define USART1_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 4) )
#define USART2_PCLK_DI()						( RCC->APB1ENR &= ~(1 << 17) )
#define USART3_PCLK_DI()						( RCC->APB1ENR &= ~(1 << 18) )
#define USART6_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 5) )

/* ====== Clock Enable & Disable Macros for UARTx peripherals ===== */
#define UART4_PCLK_EN()							( RCC->APB1ENR |= (1 << 19) )
#define UART5_PCLK_EN()							( RCC->APB1ENR |= (1 << 20) )

#define UART4_PCLK_DI() 						( RCC->APB1ENR &= ~(1 << 19) )
#define UART5_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 20) )

/* ====== Clock Enable & Disable Macros for SYSCFG peripherals ===== */
#define SYSCFG_PCLK_EN()						( RCC->APB2ENR |= (1 << 14) )

#define SYSCFG_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 14) )

/* ===== Clock Reset Macros for GPIOx peripherals ===== */
#define GPIOA_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 0);  RCC->AHB1RSTR &= ~(1 << 0); }while(0)
#define GPIOB_REG_RESET()						do{ RCC->AHB1RSTR |= (1 << 1);  RCC->AHB1RSTR &= ~(1 << 1); }while(0)
#define GPIOC_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 2);  RCC->AHB1RSTR &= ~(1 << 2); }while(0)
#define GPIOD_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 3);  RCC->AHB1RSTR &= ~(1 << 3); }while(0)
#define GPIOE_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 4);  RCC->AHB1RSTR &= ~(1 << 4); }while(0)
#define GPIOF_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 5);  RCC->AHB1RSTR &= ~(1 << 5); }while(0)
#define GPIOG_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 6);  RCC->AHB1RSTR &= ~(1 << 6); }while(0)
#define GPIOH_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 7);  RCC->AHB1RSTR &= ~(1 << 7); }while(0)
#define GPIOI_REG_RESET() 						do{ RCC->AHB1RSTR |= (1 << 8);  RCC->AHB1RSTR &= ~(1 << 8); }while(0)

/* ===== Clock Reset Macros for SPIx peripherals ===== */
#define SPI1_REG_RESET() 						do{ RCC->APB2RSTR |= (1 << 12);  RCC->APB2RSTR &= ~(1 << 12); }while(0)
#define SPI2_REG_RESET() 						do{ RCC->APB1RSTR |= (1 << 14);  RCC->APB1RSTR &= ~(1 << 14); }while(0)
#define SPI3_REG_RESET() 						do{ RCC->APB1RSTR |= (1 << 15);  RCC->APB1RSTR &= ~(1 << 15); }while(0)

/* ===== Clock Reset Macros for I2Cx peripherals ===== */
#define I2C1_REG_RESET() 						do{ RCC->APB1RSTR |= (1 << 21);  RCC->APB1RSTR &= ~(1 << 21); }while(0)
#define I2C2_REG_RESET() 						do{ RCC->APB1RSTR |= (1 << 22);  RCC->APB1RSTR &= ~(1 << 22); }while(0)
#define I2C3_REG_RESET() 						do{ RCC->APB1RSTR |= (1 << 23);  RCC->APB1RSTR &= ~(1 << 23); }while(0)

/* @GPIO_BASEADDR_TO_CODE */
#define GPIO_BASEADDR_TO_CODE(x)			  ( (x == GPIOA) ? 0 : \
												(x == GPIOB) ? 1 : \
												(x == GPIOC) ? 2 : \
												(x == GPIOD) ? 3 : \
												(x == GPIOE) ? 4 : \
												(x == GPIOF) ? 5 : \
												(x == GPIOG) ? 6 : \
												(x == GPIOH) ? 7 : \
												(x == GPIOI) ? 8 : 0 )

// EXTI IRQ numbers ( GPIO )
#define IRQ_NO_EXTI0							6
#define IRQ_NO_EXTI1							7
#define IRQ_NO_EXTI2							8
#define IRQ_NO_EXTI3							9
#define IRQ_NO_EXTI4							10
#define IRQ_NO_EXTI9_5							23
#define IRQ_NO_EXTI15_10						40

// SPI IRQ numbers
#define IRQ_NO_SPI1    							35
#define IRQ_NO_SPI2   							36
#define IRQ_NO_SPI3    							51

// I2C IRQ numbers
#define IRQ_NO_I2C1_EV							31	// event
#define IRQ_NO_I2C1_ER							32	// error
#define IRQ_NO_I2C2_EV							33	
#define IRQ_NO_I2C2_ER							34	
#define IRQ_NO_I2C3_EV							72	
#define IRQ_NO_I2C3_ER							73	

// NVIC IRQ priority
#define IRQ_NVIC_PRI0							0
#define IRQ_NVIC_PRI1							1
#define IRQ_NVIC_PRI2							2
#define IRQ_NVIC_PRI3							3
#define IRQ_NVIC_PRI4							4
#define IRQ_NVIC_PRI5							5
#define IRQ_NVIC_PRI6							6
#define IRQ_NVIC_PRI7							7
#define IRQ_NVIC_PRI8							8
#define IRQ_NVIC_PRI9							9
#define IRQ_NVIC_PRI10							10
#define IRQ_NVIC_PRI11							11
#define IRQ_NVIC_PRI12							12
#define IRQ_NVIC_PRI13							13
#define IRQ_NVIC_PRI14							14
#define IRQ_NVIC_PRI15							15

/* ===== Bit possition definitions for SPI peripheral ===== */
// CR1 = control register 1
#define SPI_CR1_CPHA							0
#define SPI_CR1_CPOL							1
#define SPI_CR1_MSTR							2
#define SPI_CR1_BR								3
#define SPI_CR1_SPE								6
#define SPI_CR1_LSBFIRST						7
#define SPI_CR1_SSI								8
#define SPI_CR1_SSM								9
#define SPI_CR1_RXONLY							10
#define SPI_CR1_DFF								11
#define SPI_CR1_CRCNEXT							12
#define SPI_CR1_CRCEN							13
#define SPI_CR1_BIDIOE							14
#define SPI_CR1_BIDIMODE						15

// CR2 = control register 2
#define SPI_CR2_RXDMAEN							0
#define SPI_CR2_TXDMAEN							1
#define SPI_CR2_SSOE							2
#define SPI_CR2_FRF								4
#define SPI_CR2_ERRIE							5
#define SPI_CR2_RXNEIE							6
#define SPI_CR2_TXEIE							7

// SR = status register
#define SPI_SR_RXNE								0
#define SPI_SR_TXE								1
#define SPI_SR_CHSIDE							2
#define SPI_SR_UDR								3
#define SPI_SR_CRCERR							4
#define SPI_SR_MODF								5
#define SPI_SR_OVR								6
#define SPI_SR_BSY								7
#define SPI_SR_FRE								8

/* ===== Bit possition definitions for I2C peripheral ===== */
// CR1
#define I2C_CR1_PE								0
#define I2C_CR1_SMBUS							1
#define I2C_CR1_SMBTYPE							3
#define I2C_CR1_ENARP							4
#define I2C_CR1_ENPEC							5
#define I2C_CR1_ENGC							6
#define I2C_CR1_NOSTRETCH						7
#define I2C_CR1_START							8
#define I2C_CR1_STOP							9
#define I2C_CR1_ACK								10
#define I2C_CR1_POS								11
#define I2C_CR1_PEC								12
#define I2C_CR1_ALERT							13
#define I2C_CR1_SWRST							15

// CR2
#define I2C_CR2_FREQ							0
#define I2C_CR2_ITERREN							8
#define I2C_CR2_ITEVFEN							9
#define I2C_CR2_ITBUFEN							10
#define I2C_CR2_DMAEN							11
#define I2C_CR2_LAST							12

// SR1
#define I2C_SR1_SB								0
#define I2C_SR1_ADDR							1
#define I2C_SR1_BTF								2
#define I2C_SR1_ADD10							3
#define I2C_SR1_STOPF							4
#define I2C_SR1_RXNE							6
#define I2C_SR1_TXE								7
#define I2C_SR1_BERR							8
#define I2C_SR1_ARLO							9
#define I2C_SR1_AF								10
#define I2C_SR1_OVR								11
#define I2C_SR1_PECERR							12
#define I2C_SR1_TIMEOUT							14
#define I2C_SR1_SMBALERT						15

// SR2
#define I2C_SR2_MSL								0
#define I2C_SR2_BSY								1
#define I2C_SR2_TRA								2
#define I2C_SR2_GENCALL							4
#define I2C_SR2_SMBDEFAULT						5
#define I2C_SR2_SMBHOST							6
#define I2C_SR2_DUALF							7
#define I2C_SR2_PEC								8

// CCR
#define I2C_CCR_CRR								0
#define I2C_CCR_DUTY							14
#define I2C_CCR_FS								15

// OAR
#define I2C_OAR1_ADD							1

// misc macros
#define ENABLE 									1
#define DISABLE 								0
#define SET										ENABLE
#define RESET 									DISABLE
#define GPIO_PIN_SET 							SET
#define GPIO_PIN_RESET 							RESET

#endif // INC_STM32F407XX_H_
