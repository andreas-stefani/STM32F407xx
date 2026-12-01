	/*
	* stm32f407xx_gpio_driver.c
	*
	*  Created on: Aug 17, 2026
	*      Author: Andreas Stefani
	*/

	#include "stm32f407xx_gpio_driver.h"

	/* ===== APIs Supported by this driver ===== */

	/* @fn			- GPIO_PeriphClkCtrl
	* @brief		- Enables and disables the GPIO peripheral clock for given GPIO port
	* @param[in] 	pGPIOx: base address of GPIO peripheral
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
	void GPIO_PeriphClkCtrl(GPIO_RegDef_t *pGPIOx, uint8_t EnORDi)
	{
		if( EnORDi == ENABLE)
		{
			if(pGPIOx == GPIOA)      { GPIOA_PCLK_EN(); }
			else if(pGPIOx == GPIOB) { GPIOB_PCLK_EN(); }
			else if(pGPIOx == GPIOC) { GPIOC_PCLK_EN(); }
			else if(pGPIOx == GPIOD) { GPIOD_PCLK_EN(); }
			else if(pGPIOx == GPIOE) { GPIOE_PCLK_EN(); }
			else if(pGPIOx == GPIOF) { GPIOF_PCLK_EN(); }
			else if(pGPIOx == GPIOG) { GPIOG_PCLK_EN(); }
			else if(pGPIOx == GPIOH) { GPIOH_PCLK_EN(); }
			else if(pGPIOx == GPIOI) { GPIOI_PCLK_EN(); }
		} 
		else 
		{
			if(pGPIOx == GPIOA)      { GPIOA_PCLK_DI(); }
			else if(pGPIOx == GPIOB) { GPIOB_PCLK_DI(); }
			else if(pGPIOx == GPIOC) { GPIOC_PCLK_DI(); }
			else if(pGPIOx == GPIOD) { GPIOD_PCLK_DI(); }
			else if(pGPIOx == GPIOE) { GPIOE_PCLK_DI(); }
			else if(pGPIOx == GPIOF) { GPIOF_PCLK_DI(); }
			else if(pGPIOx == GPIOG) { GPIOG_PCLK_DI(); }
			else if(pGPIOx == GPIOH) { GPIOH_PCLK_DI(); }
			else if(pGPIOx == GPIOI) { GPIOI_PCLK_DI(); }
		}
	}


	/* @fn			- GPIO_Init
	* @brief		- write given user settings for GPIO pin in corresponding register
	* @param[in] 	pGPIOHandle: GPIO handle (contains base address & settings) 
	* @return		- none
	*/
	void GPIO_Init(GPIO_Handle_t *pGPIOHandle){
		// ENABLE clock
		GPIO_PeriphClkCtrl(pGPIOHandle->pGPIOx, ENABLE);

		// 1. config mode
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
		{
			pGPIOHandle->pGPIOx->MODER &= ~( 0x3U << 2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // ensure cleared
			pGPIOHandle->pGPIOx->MODER |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		} else {
			// interupt mode
			if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
			{
				// can LL up to 15, as GPIO ports only have 0-15
				// the other 7(22-15) corespond to internal event sources
				EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				// clear coresponding RTSR bit
				EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}
			else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
			{
				EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				// clear coresponding FTSR bit
				EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}
			else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT)
			{
				EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}
			// config GPIO port selection in SYSCFG_EXTIREG
			uint8_t temp1=0, temp2=0;
			temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4;
			temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4;
			
			/* @GPIO_BASEADDR_TO_CODE */
			uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);

			SYSCFG_PCLK_EN(); // EXTICR writes are ignored without the SYSCFG clock
			SYSCFG->EXTICR[temp1] &= ~(0xFU << (temp2 * 4)); // ensure cleared
			SYSCFG->EXTICR[temp1] |= portcode << (temp2 * 4);
			// enable EXTI interdelivery using IMR
			EXTI->IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}

		// 2. config speed
		pGPIOHandle->pGPIOx->OSPEEDR &= ~( 0x3U << 2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // ensure cleared
		pGPIOHandle->pGPIOx->OSPEEDR |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) );

		// 3. config pull up/down
		pGPIOHandle->pGPIOx->PUPDR &= ~( 0x3U << 2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // ensure cleared
		pGPIOHandle->pGPIOx->PUPDR |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPadControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		// 4. config output type
		pGPIOHandle->pGPIOx->OTYPER &= ~( 0x1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // ensure cleared
		pGPIOHandle->pGPIOx->OTYPER |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		// 5. config alt func
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
		{
			uint32_t temp1=0, temp2=0;
			temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
			temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
			pGPIOHandle->pGPIOx->AFR[temp1] &= ~( 0xFU << 4 * temp2); // ensure cleared
 			pGPIOHandle->pGPIOx->AFR[temp1] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFuncMode << ( 4 * temp2 ));
		}
	}

	/* @fn			- GPIO_DeInit
	* @brief		- resets all the registers of the GPIO port
	* @param[in] 	pGPIOx: base addresses of GPIO peripheral x
	* @return		- none
	*/
	void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
	{
			if(pGPIOx == GPIOA) { GPIOA_REG_RESET(); }
			else if(pGPIOx == GPIOB) { GPIOB_REG_RESET(); }
			else if(pGPIOx == GPIOC) { GPIOC_REG_RESET(); }
			else if(pGPIOx == GPIOD) { GPIOD_REG_RESET(); }
			else if(pGPIOx == GPIOE) { GPIOE_REG_RESET(); }
			else if(pGPIOx == GPIOF) { GPIOF_REG_RESET(); }
			else if(pGPIOx == GPIOG) { GPIOG_REG_RESET(); }
			else if(pGPIOx == GPIOH) { GPIOH_REG_RESET(); }
			else if(pGPIOx == GPIOI) { GPIOI_REG_RESET(); }
	}

	/* @fn			- GPIO_ReadFromInputPin
	* @brief		- reads data from PinNum pin ( 0 or 1)
	* @param[in] 	pGPIOx: base address of GPIO peripheral x
	* @param[in]	PinNum: pin number, data from @GPIO_PIN_NO 
	* @return		- read data
	*/
	uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum)
	{
		uint8_t value = 0;
		value = (uint8_t)((pGPIOx->IDR >> PinNum) & 0x00000001 );
		return value;
	}

	/* @fn			- GPIO_ReadFromInputPort
	* @brief		- reads data from PinNum port ( 00/01/10/11)
	* @param[in] 	pGPIOx: base address of GPIO peripheral x
	* @return		- none
	*/
	uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
		uint16_t value = 0;
		value = (uint16_t)((pGPIOx->IDR));
		return value;
	}

	/* @fn			- GPIO_WriteToOuputPin
	* @brief		- writes 1 byte to GPIO port pin PinNum
	* @param[in] 	pGPIOx: base address of GPIO peripheral x
	* @param[in]	PinNum: pin number, writes data to @GPIO_PIN_NO 
	* @param[in]	- Value: value to be written
	* @return		- none
	*/
	void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum, uint8_t Value){
		if(Value == GPIO_PIN_SET)
		{
			pGPIOx->ODR |= (1 << PinNum);
		} else {
			pGPIOx->ODR &= ~(1<< PinNum);
		}	
	}

	/* @fn			- GPIO_WriteToOutputPort
	* @brief		- writes 2 bytes to GPIO port
	* @param[in] 	pGPIOx: base address of GPIO peripheral x
	* @param[in]	- Value: value to be written
	* @return		- none
	*/
	void GPIO_WriteToOuputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value){
		pGPIOx->ODR = Value;
	}

	/* @fn			- GPIO_ToggleOutputPin
 	* @brief		- toggles the output state of pin PinNum
 	* @param[in] 	GPIO_RegDef_t: base address of GPIO peripheral x
 	* @param[in]	PinNum: @GPIO_PIN_NO
 	* @return		- none
 	*/
	void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNum){
		pGPIOx->ODR ^= (1 << PinNum);
	}

	/* @fn			- GPIO_IRQInterruptConfig
	* @brief		- configures the corresponding registers for setting up interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
	void GPIO_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi){
		if( EnORDi == ENABLE)
		{	// SET
			if(IRQNum <= 31)
			{
				*NVIC_ISER0 = ( 1 << IRQNum);
			}
			else if (IRQNum < 64)
			{	
				*NVIC_ISER1 = ( 1 << (IRQNum%32) );
			}
			else if (IRQNum < 96)
			{
				*NVIC_ISER2 = ( 1 << (IRQNum%64) );
			}
		}
		else
		{	// CLEAR
			if(IRQNum <= 31)
			{
				*NVIC_ICER0 = ( 1 << IRQNum);
			}
			else if (IRQNum < 64)
			{	
				*NVIC_ICER1 = ( 1 << (IRQNum%32) );
			}
			else if (IRQNum < 96)
			{
				*NVIC_ICER2 = ( 1 << (IRQNum%64) );
			}
		}
	}

	/* @fn			- GPIO_IRQPriorityConfig
	* @brief		- sets up the priority of the interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	IRQPrio: interupt request number priority
	* @return		- none
	*/
	void GPIO_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPrio){
		uint8_t iprx = IRQNum / 4;
		uint8_t iprx_sect = IRQNum % 4;

		uint8_t shift = ( iprx_sect * 8 ) + ( 8 - NO_PR_BITS_IMPLEMENTED ); 
		*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFU << (iprx_sect * 8 + 4)); // clear old priority
		*(NVIC_PR_BASE_ADDR + iprx) |= IRQPrio << shift ;
	}

	/* @fn			- GPIO_IRQHandling
	* @brief		- handles the IRQ
	* @param[in] 	PinNum: @GPIO_PIN_NO
	* @return		- none
	*/
	void GPIO_IRQHandling(uint8_t PinNum){
		// clear EXTI PR register 
	    if(EXTI->PR & (1 << PinNum))
	    {
	        EXTI->PR = (1 << PinNum);
	    }
	}
