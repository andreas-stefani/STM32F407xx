/*
 * stm32f407xx_i2c_driver.c
 *
 *  Created on: Aug 25, 2026
 *  Author: Andreas Stefani 
 */

#include <stdint.h>
#include "stm32f407xx_i2c_driver.h"

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t RnW);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);
static uint32_t RCC_GetPCLKValue(void);
static uint8_t RCC_GetPLLOutputClock(void);

#define I2C_RNW_WRITE		0
#define I2C_RNW_READ		1

	/* @fn			- I2C_Init
	* @brief		- write given user settings I2C peripheral in corresponding register
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
    void I2C_Init(I2C_Handle_t *pI2CHandle){

		// EN peri clock
		I2C_PeriphClkCtrl(pI2CHandle->pI2Cx, ENABLE);
        
		// ACK BIT (10th), to ACK received bytes(slave) OR to send ACK after receiving a byte(master)
        pI2CHandle->pI2Cx->CR1 |= (pI2CHandle->I2C_Config.I2C_ACKControl << I2C_CR1_ACK);

		// FREQ BIT (5:0), to set the frequency of the peripheral clock
		uint32_t pclk1 = RCC_GetPCLKValue() / 1000000U; // in MHz
		pI2CHandle->pI2Cx->CR2 |= pclk1 & 0x3F; 

		// ADD bit (7:1), to set the device address of the slave
		pI2CHandle->pI2Cx->OAR1 |= (pI2CHandle->I2C_Config.I2C_DeviceAddr << I2C_OAR1_ADD);
		// required by the Reference Manual
		pI2CHandle->pI2Cx->OAR1 |= (1 << 14);

		// CCR calc
		uint16_t ccr_value = 0;
		if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCLSpeed_SM){
			// Standard Mode
			ccr_value =  RCC_GetPCLKValue() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
			ccr_value &= 0xFFF;
			pI2CHandle->pI2Cx->CCR |= ccr_value;
		}
		else {
			// Fast Mode
			// F/S bit (15), to set the speed mode
			pI2CHandle->pI2Cx->CCR |= ( 1 << I2C_CCR_FS);
			// DUTY bit (14), to set the duty cycle
			pI2CHandle->pI2Cx->CCR |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << I2C_CCR_DUTY);

			if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FMDutyCycle_2){
				ccr_value =  RCC_GetPCLKValue() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
			}
			else {
				ccr_value =  RCC_GetPCLKValue() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
			}
			ccr_value &= 0xFFF;
			pI2CHandle->pI2Cx->CCR |= ccr_value;
		}

		// TRISE configuration
		uint8_t trise;
		if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCLSpeed_SM){
			// Standard Mode
			trise = RCC_GetPCLKValue() / 1000000U + 1;
		}
		else {
			trise = ((RCC_GetPCLKValue() / 1000000U) * 300U) / 1000U + 1;	
		}
		pI2CHandle->pI2Cx->TRISE = trise & 0x3FU;
    }

    /* @fn			- I2C_DeInit
	* @brief		- revert to default based on I2C peripheral used
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
    void I2C_DeInit(I2C_Handle_t *pI2CHandle){
		if(pI2CHandle->pI2Cx == I2C1)      { I2C1_REG_RESET(); }
		else if(pI2CHandle->pI2Cx == I2C2) { I2C2_REG_RESET(); }
		else if(pI2CHandle->pI2Cx == I2C3) { I2C3_REG_RESET(); }
	}

	/* < Master Data Send >

	SDA :	S |	   	| Address | A |			    | Data 1 | A | Data 2 | ...	| Data N | A |		 | P
	EVENTS:   | EV5 |			  | EV6 | EV8_1 | EV8    |   | EV8	  | EV8	|			 | EV8_2 |

	(*) EV5/6/9/8_1/8_2 will strech SCL to low until they're finished
	
	(1) EV5: SR1_SB = 1, master executed start condition
	=> CLEARED by reading SR1 register + writing DR register with address
	(2) EV6: SR1_ADDR = 1, master executed Address Phase ( won't happen if NACK is received)
	=> CLEARED by reading SR1 register + reading SR2 register
	(3) EV8_1 : SR1_TxE = 1, shift register EMPTY + data register EMPTY
	=> CLEARED by writing data in DR register
	(4) EV8 : SR1_TxE = 1, shift register NOT EMPTY + data register EMPTY
	=> CLEARED by writing data in DR register
	+--------------------------------------------------------------------+
	| EV8_1 shift and DR reg empty 									     |
	| -> data from DR reg instantly move to shift register to transmit   |
    | -> DR reg then empty, but shift reg may not be					 | 
	| -> wait for ACK from slave (data received)						 |
	| -> shift reg is empty, put data from DR reg to shift reg			 |
	| -> continue cycle													 |
	+--------------------------------------------------------------------+
	(5) EV8_2: SR1_TxE = 1 + SR1_BTF = 1, program stop request
	=> CLEARED by the hardware stop condition
	[ BTF = 1 when Data + Shift register BOTH empty] */
	/* @fn			- I2C_MasterSendData
	* @brief		- send data in buffer to slave with addresss slaveAddr
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @param[in] 	pTxBuff: pointer to buffer cotaining data
	* @param[in] 	Len: length of buffer
    * @param[in] 	slaveAddr: address of slave 
	* @return		- none
    */
	void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr){
		// 1. Generate Start Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		// 2. Wait until SB is cleared = start generation complete (SCK stretched)
		while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

		// 3. Send address of slave + r/nw bit set to 0 (write) = 8 bits total
		I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,slaveAddr,I2C_RNW_WRITE);

		// 4. confirm tha address phase is completed by checking ADDR flag in SR1
		while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

		// 5. Clear ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		// 6. send data until len = 0
		while(Len > 0)
		{
			while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
			// read buffer, progress buffer, subtract from length
			pI2CHandle->pI2Cx->DR = *pTxBuff;
			pTxBuff++;
			Len--;
		}

		// 7. wait for TXE=1 and BTF = 1 before generating stop condition
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));
		while (!I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_BTF));

		// 8. generate stop condition OR repeated start
		if(Sr == I2C_SR_DIS)
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
	}

	/* < Master Data Receive >

	SDA : | S |	   	| Address | A |		| Data 1 | A | Data 2 | A |    ...    | Data N | NA | P	  |
	EVENTS:   | EV5 |			  | EV6 | 			 | EV7    |   | EV7 	  | EV7_1  |	| EV7 |
																			   (A)		 = STOP SENDING DATA
	(*) EV5/6/9/8_1/8_2 will strech SCL to low until they're finished
	
	(1) EV5: SR1_SB = 1, master executed start condition
	=> CLEARED by reading SR1 register + writing DR register with address
	(2) EV6: SR1_ADDR = 1, master executed Address Phase ( won't happen if NACK is received)
	=> CLEARED by reading SR1 register + reading SR2 register
	(3) EV7 : SR1_RxNE = 1, receive buffer NOT EMPTY
	=> CLEARED by reading data from DR register
	(4) EV7_1 : SR1_RxNE = 1, receive buffer NOT EMPTY
	=>  CLEARED by reading data from DR register, program ACK = 0 (NACK) + STOP request

	WHEN LEN = 2 of buffer to be received we need to set up for termination - EV7_1 step ( see (A))
	-> ACK = 0 so slave stops sending data ( this and next cycle, receive 2 more bytes = Len, good)
	-> STOP = 1 to terminate the transaction
	-> then read data from DR to continue execution (stretching)
	*/
	/* @fn			- I2C_MasterReceiveData
	* @brief		- send data in buffer to slave with addresss slaveAddr
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @param[in] 	pRxBuff: pointer to buffer cotaining data
	* @param[in] 	Len: length of buffer
    * @param[in] 	slaveAddr: address of slave 
	* @return		- none
    */	
	void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr){
    // 1. Generate Start Condition
    I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

    // 2. Wait until SB is cleared = start generation complete (SCL stretched)
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

    // 3. Send address of slave + r/nw bit set to 1 (read) = 8 bits total
    I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, slaveAddr, I2C_RNW_READ);

    // 4. confirm tha address phase is completed by checking ADDR flag in SR1
    while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

    // 5. special case: single byte read needs NACK programmed BEFORE ADDR is cleared
    if(Len == 1){
        // ACK = 0
        I2C_ACKManage(pI2CHandle, I2C_ACKControl_DIS);

        // Clear ADDR flag
        I2C_ClearADDRFlag(pI2CHandle);

        // when RXNE = 1
        while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

        // STOP = 1
        // generate stop condition OR repeated start
        if(Sr == I2C_SR_DIS)
        	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

        // read DR, progress buffer, subtract from length
        *pRxBuff = pI2CHandle->pI2Cx->DR;
        pRxBuff++;
        Len--; // = 0 FINISHED

		// revert ack bit
		if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACKControl_EN)
			I2C_ACKManage(pI2CHandle, I2C_ACKControl_EN);
		
		return;
    }

    // 5. Clear ADDR flag
    I2C_ClearADDRFlag(pI2CHandle);

    // 6. receive data until len = 0
    while(Len > 0)
    {
        // when RXNE = 1
        while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

        // 7. WHEN LEN = 2 we need to set up for termination
        if(Len == 2){
            // ACK = 0
            pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
            // STOP = 1
            // 8. generate stop condition OR repeated start
			if(Sr == I2C_SR_DIS)
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
        }

        // read DR, progress buffer, subtract from length
        *pRxBuff = pI2CHandle->pI2Cx->DR;
        pRxBuff++;
        Len--;
    }
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACKControl_EN)
		I2C_ACKManage(pI2CHandle, I2C_ACKControl_EN);
}

	/* @fn				- I2C_MasterSendDataIT
	* @brief		- send data in buffer to slave with addresss slaveAddr
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @param[in] 	pTxBuff: pointer to buffer cotaining data
	* @param[in] 	Len: length of buffer
	* @param[in] 	slaveAddr: address of slave 
	* @return		- none
	*/
	uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr){
		uint8_t busyState = pI2CHandle->TxRxState;

		if( busyState != I2C_BUSY_IN_TX && busyState !=I2C_BUSY_IN_RX){
			pI2CHandle->pTxBuffer = pTxBuff;
			pI2CHandle->TxLen = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
			pI2CHandle->slaveAddr = slaveAddr;
			pI2CHandle->Sr = Sr;

				// START = 1
				I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
				// ITBUFEN = 1 (Interrupt Buffer Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);
				// ITEVFEN = 1 (Interrupt Event Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVFEN);
				// ITERREN = 1 (Interrupt Error Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
		}
		return busyState;
	}

	/* @fn				- I2C_MasterReceiveDataIT
		* @brief		- send data in buffer to slave with addresss slaveAddr
		* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
		* @param[in] 	pRxBuff: pointer to buffer cotaining data
		* @param[in] 	Len: length of buffer
		* @param[in] 	slaveAddr: address of slave 
		* @return		- none
		*/	
	uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr){
		uint8_t busyState = pI2CHandle->TxRxState;

		if( busyState != I2C_BUSY_IN_TX && busyState !=I2C_BUSY_IN_RX){
			pI2CHandle->pRxBuffer = pRxBuff;
			pI2CHandle->RxLen = Len;
			pI2CHandle->RxSize = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
			pI2CHandle->slaveAddr = slaveAddr;
			pI2CHandle->Sr = Sr;

				// START = 1
				I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
				// ITBUFEN = 1 (Interrupt Buffer Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);
				// ITEVFEN = 1 (Interrupt Event Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVFEN);
				// ITERREN = 1 (Interrupt Error Enable)
				pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
		}
		return busyState;
	}

    /* @fn			- I2C_PeriphClkCtrl
	* @brief		- Enables and disables the I2C peripheral clock
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
    void I2C_PeriphClkCtrl(I2C_RegDef_t *pI2Cx, uint8_t EnORDi){
        if( EnORDi == ENABLE)
		{
			if(pI2Cx == I2C1)      { I2C1_PCLK_EN(); }
			else if(pI2Cx == I2C2) { I2C2_PCLK_EN(); }
			else if(pI2Cx == I2C3) { I2C3_PCLK_EN(); }
		} 
		else 
		{
			if(pI2Cx == I2C1)      { I2C1_PCLK_DI(); }
			else if(pI2Cx == I2C2) { I2C2_PCLK_DI(); }
			else if(pI2Cx == I2C3) { I2C3_PCLK_DI(); }
		}
	}

	/* @fn			- I2C_PeripheralControl
	* @brief		- 0 or 1 PE bit (turns the I2C peripheral on/off)
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
	void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnORDi){
		if(EnORDi == ENABLE)
			pI2Cx->CR1 |= (1 << I2C_CR1_PE);
		else
			pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}

	/* @fn			- I2C_IRQInterruptConfig
	* @brief		- configures the corresponding registers for setting up interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
    void I2C_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi){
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

	/* @fn			- I2C_IRQPriorityConfig
	* @brief		- sets up the priority of the interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	IRQPrio: interupt request number priority
	* @return		- none
	*/
    void I2C_IRQPriorityConfig( uint8_t IRQNum, uint32_t IRQPrio){
        uint8_t iprx = IRQNum / 4;
		uint8_t iprx_sect = IRQNum % 4;

		uint8_t shift = ( iprx_sect * 8 ) + ( 8 - NO_PR_BITS_IMPLEMENTED ); 
		*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFU << (iprx_sect * 8 + 4)); // clear old priority
		*(NVIC_PR_BASE_ADDR + iprx) |= IRQPrio << shift ;
    }

	/* @fn			- I2C_EV_IRQHandling
	* @brief		- handles I2C event interrupts (SB, ADDR, BTF, STOPF, TXE, RXNE)
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
	void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle){
		uint32_t ITEVDEN_bit = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITEVFEN);
		uint32_t ITBUFEN_bit = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITBUFEN);

		// SB(START BIT) event, only master 
		uint32_t temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_SB);
		if( temp && ITEVDEN_bit){ 
			// SB = 1 means Start Condition has happened
			// now we do the address phase
			uint8_t rnw;
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
				rnw = I2C_RNW_WRITE;
			else
				rnw = I2C_RNW_READ;
			I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx,pI2CHandle->slaveAddr,rnw);			
		}

		// ADDR event
		temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ADDR);
		if( temp && ITEVDEN_bit){
			// CLEAR addr bit
			I2C_ClearADDRFlag(pI2CHandle);
		}

		// BTF event
		// if in TRANSMITION: BTF=1 + TXE=1, BOTH dr and sr EMPTY
		// if in RECEIVING: BTF=1 + RXNE=1, BOTH dr and sr FULL
		temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BTF);
		if( temp && ITEVDEN_bit){
			if(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE)){
				// ensure that TXE = 1
				if(pI2CHandle->TxLen == 0) {
					if(pI2CHandle->Sr == I2C_SR_DIS)	
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					I2C_CloseSendData(pI2CHandle);	
				}
			}
			else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX && (pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE))){
				// BTF+RXNE in RX: DR and SR both full
				// RXNE handler below already handles bytes as they arrive, so ok
			}
			// I2C_ApplicationEventCallback();
		}

		// STOPF flag ( stop detection, SLAVE only)
		temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_STOPF);
		if( temp && ITEVDEN_bit){
			pI2CHandle->pI2Cx->CR1 |= 0x0;
			// I2C_ApplicationEventCallback(STOP);		
		}

		// TXE
		temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE);
		if( temp && ITEVDEN_bit && ITBUFEN_bit){
			// device  mode = master 
			if(pI2CHandle->pI2Cx->SR2 & 1 << I2C_SR2_MSL){
				if( pI2CHandle->TxRxState == I2C_BUSY_IN_TX){
					if (pI2CHandle->TxLen > 0){
						// read from DR, progress buff + len--
						pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);
						pI2CHandle->TxLen--;
						pI2CHandle->pTxBuffer++;
					}
				}
			}
			else { // device mode = slave
				if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)){
					// I2C_ApplicationCallback(ER_DATA_REQ)
				}
			}
		}

		// RXNE
		temp = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_RXNE);
		if( temp && ITEVDEN_bit && ITBUFEN_bit){
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL)){
				if( pI2CHandle->TxRxState == I2C_BUSY_IN_RX){
					if(pI2CHandle->RxSize == 1){
						*(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
						pI2CHandle->RxLen--;
					}
					if(pI2CHandle->RxSize > 1){
						if(pI2CHandle->RxLen == 2){
							I2C_ACKManage(pI2CHandle,I2C_ACKControl_DIS);
					}
					*(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->DR;
					pI2CHandle->pRxBuffer++;
					pI2CHandle->RxLen--;
					}
					if(pI2CHandle->RxLen == 0){
						if(pI2CHandle->Sr == I2C_SR_DIS)	
							I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
						I2C_CloseReceiveData(pI2CHandle);		
					}
				}
			}
			else { // device mode = slave
				if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)){
					// I2C_ApplicationCallback(ER_DATA_RCV)
				}
			}
		}

	}
	
	/* @fn			- I2C_ER_IRQHandling
	* @brief		- handles I2C error interrupts (BERR, ARLO, AF, OVR, TIMEOUT)
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
	void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle){

		uint32_t temp1,temp2;

		// ITERREN bit in CR2, tells us if error interrupts are enabled
		temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);

		// BERR flag, bus error
		temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_BERR);
		if(temp1 && temp2)
		{
			// clear BERR flag
			pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);
			// notify application
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
		}

		// ARLO flag, arbitration lost
		temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
		if(temp1 && temp2)
		{
			// clear ARLO flag
			pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_ARLO);
			// notify application
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);
		}

		// AF flag, ACK failure
		temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
		if(temp1 && temp2)
		{
			// clear AF flag
			pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_AF);
			// notify application
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);
		}

		// OVR flag, overrun/underrun
		temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
		if(temp1 && temp2)
		{
			// clear OVR flag
			pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_OVR);
			// notify application
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_OVR);
		}

		// TIMEOUT flag
		temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
		if(temp1 && temp2)
		{
			// clear TIMEOUT flag
			pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_TIMEOUT);
			// notify application
			I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_TIMEOUT);
		}
	}

	/* @fn			- RCC_GetPCLKValue
	* @brief		- calculates the PCLK value based on the RCC register settings
	* @return		- PCLK value
	*/
    static uint32_t RCC_GetPCLKValue(){
		uint32_t pckl1 = 0U, sysclk = 0U, ahbp, apb1p;
		uint32_t AHB_PreScalerValues[8] = {2, 4, 8, 16, 64, 128, 256, 512};
		uint32_t APB1_PreScalerValues[4] = {2, 4, 8, 16};

		/* HSE-----|									....
		   HSI-----|   SYSTEM CLK						|
		   PLLCLK--|================= AHB PRESCALAR-----|
		   PLLR ---|				  ( /1,2,..,512)	|								   +--------------+
		   												|______ APB1 PRESCALAR =========== |ABP1 PERIP CLK|
														        ( /1,2,4,8,16)			   +--------------+
			(1)								(2)						  (3)
		*/

		// (1) SWS bits [3:2] in CFGR, tells us mode sysclk
		uint8_t clcsrc = (RCC->CFGR >> 2) & 0x3U;
		if(clcsrc == 0) // HSI
		{
			sysclk = 16000000U;
		}
		else if(clcsrc == 1) // HSE
		{
			sysclk = 8000000U;
		}
		else if(clcsrc == 2) // PLL
		{
			sysclk = RCC_GetPLLOutputClock();
		}

		// (2) HPRE bits [7:4] in CFGR, tells us AHB PRESCALAR
		clcsrc = (RCC->CFGR >> 4) & 0xFU;
		if(clcsrc < 8){
			ahbp = 1U;
		}
		else {
			ahbp = AHB_PreScalerValues[clcsrc - 8];
		}

		// (3) PRE1 bits [12:10] in CFGR, tells us APB1 PRESCALAR
		clcsrc = (RCC->CFGR >> 10) & 0x7U;
		if(clcsrc < 4){
			apb1p = 1U;
		}
		else {
			apb1p = APB1_PreScalerValues[clcsrc - 4];
		}

		pckl1 = (sysclk / ahbp) / apb1p;
		return pckl1;
    }

	/* @fn			- RCC_GetPLLOutputClock
	* @brief		- calculates the PLL output clock value
	* @return		- PLL output clock value
    */
	static uint8_t RCC_GetPLLOutputClock(){
		return 0;
	}

	/* @fn			- I2C_ApplicationEventCallback
	* @brief		- weak callback implemented by the application to handle I2C events/errors
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @param[in] 	event: event or error code that triggered the callback
	* @return		- none
    */
	__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t event){}

	/* @fn			- I2C_GetFlagStatus
	* @brief		- checks whether a given flag is set in the SR1 register
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @param[in] 	FlagName: name of the flag to check
	* @return		- FLAG_SET or FLAG_RESET
    */
    uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName){
		if(pI2Cx->SR1 & FlagName)
			return FLAG_SET;
		return FLAG_RESET;
	}

	/* @fn			- I2C_ACKManage
	* @brief		- enables or disables the ACK bit in CR1
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
    */
	void I2C_ACKManage(I2C_Handle_t *pI2CHandle, uint8_t EnORDi){
		if( EnORDi == I2C_ACKControl_DIS)
			pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
		else
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
	}

	/* @fn			- I2C_GenerateStartCondition
	* @brief		- generates a start condition on the bus
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @return		- none
    */
	static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx){
		pI2Cx->CR1 |= (1 << I2C_CR1_START);
	}

	/* @fn			- I2C_ExecuteAddressPhase
	* @brief		- sends the slave address with the read/write bit appended
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @param[in] 	slaveAddr: address of slave
	* @param[in] 	RnW: I2C_RNW_WRITE or I2C_RNW_READ
	* @return		- none
    */
	static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t RnW){
		// 0x6767676[0]
		slaveAddr = slaveAddr << 1;

		if(RnW == I2C_RNW_WRITE)
			slaveAddr &= ~(1);			// 0 = write 
		else
			slaveAddr |= 1;				// 1 = read

		pI2Cx->DR = slaveAddr;
	}

	/* @fn			- I2C_ClearADDRFlag
	* @brief		- clears the ADDR flag by reading SR1 then SR2; disables ACK first if a single-byte master receive is in progress
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
	static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle){
	uint32_t dummyRead;
	// device mode
	if(pI2CHandle->pI2Cx->SR2 & ( 1 << I2C_SR2_MSL)){ // master mode
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX && pI2CHandle->RxLen == 1){
			// dissable ACK
			I2C_ACKManage(pI2CHandle, I2C_ACKControl_DIS);
		}

		// clear ADDR
		dummyRead = pI2CHandle->pI2Cx->SR1;
		dummyRead = pI2CHandle->pI2Cx->SR2;
		(void)dummyRead;
	}
	else {											   // slave mode
		// clear ADDR 
		dummyRead = pI2CHandle->pI2Cx->SR1;
		dummyRead = pI2CHandle->pI2Cx->SR2;
		(void)dummyRead;
	}
}

	/* @fn			- I2C_CloseReceiveData
	* @brief		- closes an interrupt-based receive transaction and resets the handle's RX state
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
	void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle){
		// ITBUFEN = 1 (Interrupt Buffer Enable)
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);
		// ITEVFEN = 1 (Interrupt Event Enable)
		pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVFEN);

		pI2CHandle->pRxBuffer = NULL;
		pI2CHandle->RxLen = 0;
		pI2CHandle->RxSize = 0;
		pI2CHandle->TxRxState = I2C_READY;
		if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACKControl_EN)
			I2C_ACKManage(pI2CHandle,I2C_ACKControl_EN);
	}

	/* @fn			- I2C_CloseSendData
	* @brief		- closes an interrupt-based send transaction and resets the handle's TX state
	* @param[in] 	pI2CHandle: I2C handle(base address & configurations)
	* @return		- none
    */
	void I2C_CloseSendData(I2C_Handle_t *pI2CHandle){
		// ITBUFEN = 1 (Interrupt Buffer Enable)
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);
		// ITEVFEN = 1 (Interrupt Event Enable)
		pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVFEN);

		pI2CHandle->TxRxState = I2C_READY;
		pI2CHandle->pTxBuffer = NULL;
		pI2CHandle->TxLen = 0;
	}
	
	/* @fn			- I2C_GenerateStopCondition
	* @brief		- generates a stop condition on the bus
	* @param[in] 	pI2Cx: base address of I2C peripheral
	* @return		- none
    */
	static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx){
		pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
	}