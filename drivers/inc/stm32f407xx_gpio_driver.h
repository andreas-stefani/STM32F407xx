/*
 * stm32f407xx_gpio_driver.h
 *
 *  Created on: Aug 17, 2026
 *  Author: Andreas Stefani 
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

typedef struct{
	uint8_t GPIO_PinNumber;					/**< @GPIO_PIN_NO */
	uint8_t GPIO_PinMode;					/**< @GPIO_MODE_PIN */
	uint8_t GPIO_PinSpeed;					/**< @GPIO_OSPEED_PIN */
	uint8_t GPIO_PinPuPadControl;			/**< @GPIO_PUPD_PIN */
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFuncMode;
}GPIO_PinConfig_t;

typedef struct{
	GPIO_RegDef_t *pGPIOx;					/**< Pointer with the base address of the GPIO peripheral which the pin belongs	*/
	GPIO_PinConfig_t GPIO_PinConfig;		/**< Configuration settings of GPIO peripheral */
}GPIO_Handle_t;

/* ===== GPIO macros ===== */
/* @GPIO_PIN_NO */
#define GPIO_PIN_NO_0 		0
#define GPIO_PIN_NO_1 		1
#define GPIO_PIN_NO_2 		2
#define GPIO_PIN_NO_3 		3
#define GPIO_PIN_NO_4 		4
#define GPIO_PIN_NO_5 		5
#define GPIO_PIN_NO_6 		6
#define GPIO_PIN_NO_7 		7
#define GPIO_PIN_NO_8 		8
#define GPIO_PIN_NO_9 		9
#define GPIO_PIN_NO_10 		10
#define GPIO_PIN_NO_11		11
#define GPIO_PIN_NO_12 		12
#define GPIO_PIN_NO_13		13
#define GPIO_PIN_NO_14		14
#define GPIO_PIN_NO_15		15

/* @GPIO_MODE_PIN */
#define GPIO_MODE_IN 		0
#define GPIO_MODE_OUT 		1
#define GPIO_MODE_ALTFN 	2
#define GPIO_MODE_ANALOG 	3
#define GPIO_MODE_IT_FT		4				// InterupT Falling edge Trigger
#define GPIO_MODE_IT_RT		5				// InterupT Rising edge Trigger
#define GPIO_MODE_IT_RFT	6				// InterupT Rising/Falling edge Trigger

/* @GPIO_OTYPE_PIN */
#define GPIO_OTYPE_PP		0
#define GPIO_OTYPE_OD		1

/* @GPIO_OSPEED_PIN */
#define GPIO_OSPEED_L		0				// low
#define GPIO_OSPEED_M		1				// medium
#define GPIO_OSPEED_H		2				// high
#define GPIO_OSPEED_VH		3				// very HIGH

/* @GPIO_PUPD_PIN */
#define GPIO_PUPD_NONE		0
#define GPIO_PUPD_PU		1
#define GPIO_PUPD_PD		2



/* ===== APIs Supported by this driver ===== */
// init - deinit
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

// peripheral clock setup
void GPIO_PeriphClkCtrl(GPIO_RegDef_t *pGPIOx, uint8_t EnORDi);

// read-write data
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum, uint8_t Value);
void GPIO_WriteToOuputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum);

// handle interrupts
void GPIO_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi);
void GPIO_IRQPriorityConfig( uint8_t IRQNum, uint32_t IRQPrio);
void GPIO_IRQHandling(uint8_t PinNum);

#endif // #ifndef INC_STM32F407XX_GPIO_DRIVER_H_
