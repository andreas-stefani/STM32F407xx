    /*
	* stm32f407xx_spi_driver.c
	*
	*  Created on: Aug 20, 2026
	*      Author: Andreas Stefani
	*/
    #include "stm32f407xx_spi_driver.h"
	static void SPI_TXE_ITHandle(SPI_Handle_t *pSPIHandle);
	static void SPI_RXNE_ITHandle(SPI_Handle_t *pSPIHandle);
	static void SPI_OVR_ITHandle(SPI_Handle_t *pSPIHandle);

  	/* ===== APIs Supported by this driver ===== */

	/* @fn			- SPI_Init
	* @brief		- write given user settings SPI peripheral in corresponding register
	* @param[in] 	pSPIHandle: SPI handle(base address & configurations)
	* @return		- none
    */
    void SPI_Init(SPI_Handle_t *pSPIHandle){
        // ENABLE clock
        SPI_PeriphClkCtrl(pSPIHandle->pSPIx, ENABLE);

        // 1. device mode
        pSPIHandle->pSPIx->CR1 &= ~(1 << SPI_CR1_MSTR); // clear
        pSPIHandle->pSPIx->CR1 |= pSPIHandle->SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR; // set

        // 2. bus config
        if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FD)
        {   // BIDIMODE = 0 (2 line)
            pSPIHandle->pSPIx->CR1 &= ~(1 << SPI_CR1_BIDIMODE);
        }
        else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HD)
        {
            // BIDIMODE = 1 (1 line)
            pSPIHandle->pSPIx->CR1 |= 1 << SPI_CR1_BIDIMODE;
            // BIDIOE configured when send/recieve data
        }
        else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
        {
            // BIDIMODE = 0 (2 line)
            pSPIHandle->pSPIx->CR1 &= ~(1 << SPI_CR1_BIDIMODE);
            // RXONLY = 1
            pSPIHandle->pSPIx->CR1 |= (1 << SPI_CR1_RXONLY);
        }

        // 3. sclk speed
        pSPIHandle->pSPIx->CR1 &= ~(0x7 << SPI_CR1_BR);
        pSPIHandle->pSPIx->CR1 |= (pSPIHandle->SPI_Config.SPI_SCLKSpeed << SPI_CR1_BR);

        // 4. DFF
        pSPIHandle->pSPIx->CR1 &= ~(0x1 << SPI_CR1_DFF);
        pSPIHandle->pSPIx->CR1 |= (pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF);

        // 5. CPOL
        pSPIHandle->pSPIx->CR1 &= ~(0x1 << SPI_CR1_CPOL);
        pSPIHandle->pSPIx->CR1 |= (pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL);

        // 6. CPHA
        pSPIHandle->pSPIx->CR1 &= ~(0x1 << SPI_CR1_CPHA);
        pSPIHandle->pSPIx->CR1 |= (pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA);

        // 7. SSM
        pSPIHandle->pSPIx->CR1 &= ~(0x1 << SPI_CR1_SSM);
        pSPIHandle->pSPIx->CR1 |= (pSPIHandle->SPI_Config.SPI_SSM << SPI_CR1_SSM);
    }

	/* @fn			- SPI_DeInit
	* @brief		- revert to default based on SPI peripheral used
	* @param[in] 	pSPIHandle: SPI handle(base address & configurations)
	* @return		- none
    */
    void SPI_DeInit(SPI_Handle_t *pSPIHandle){
        if(pSPIHandle->pSPIx == SPI1){ SPI1_REG_RESET(); }
        else if(pSPIHandle->pSPIx == SPI2){ SPI2_REG_RESET(); }
        else if(pSPIHandle->pSPIx == SPI3){ SPI3_REG_RESET(); }
    }

    /* @fn			- SPI_PeriphClkCtrl
	* @brief		- Enables and disables the SPI peripheral clock
	* @param[in] 	pSPIx: base address of SPI peripheral
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
    void SPI_PeriphClkCtrl(SPI_RegDef_t *pSPIx, uint8_t EnORDi)
    {
		if( EnORDi == ENABLE)
		{
			if(pSPIx == SPI1)      { SPI1_PCLK_EN(); }
			else if(pSPIx == SPI2) { SPI2_PCLK_EN(); }
			else if(pSPIx == SPI3) { SPI3_PCLK_EN(); }
		} 
		else 
		{
			if(pSPIx == SPI1)      { SPI1_PCLK_DI(); }
			else if(pSPIx == SPI2) { SPI2_PCLK_DI(); }
			else if(pSPIx == SPI3) { SPI3_PCLK_DI(); }
	    }
    }
    
    /* @fn			- SPI_SendData
	* @brief		- send message to receiver
	* @param[in] 	pSPIx: base address of SPI peripheral
    * @param[in]    pTxBuff: transmit buffer that contains the message
	* @param[in]	Len: length of buffer pTxBuff
	* @return		- none
    * @note         - blocking type API(while)
	*/
    void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuff, uint32_t Len){
        while(Len > 0){
            // check if flag value is 1 => TX reg not empty
            while (SPI_GetFlagStatus(pSPIx,SPI_TXE_FLAG) == FLAG_RESET);

            if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
            {   // 16 bits transfer
                // make data register point to data of buffer
                pSPIx->DR = *((uint16_t *)pTxBuff);                      // reads 16 bits(uint16) ok same as dff
                pTxBuff+=2;                                               // progress buffer by 2 elements
                // (uint16_t)pTxbuff++; same thing
                Len-=2;                                                   // decrease size of Len as 2 elements were read
            }
            else
            {   // 8 bits transfer ( DFF already set! )
                pSPIx->DR = *pTxBuff ;                                    // reads 8 bits(uint8) ok same as dff
                pTxBuff++;                                                // progress buffer by 1 element
                Len--;                                                    // decrease size of Len as 1 element was read
            }
        }
        return;
    }

    /* @fn			- SPI_ReceiveData
	* @brief		- recieve data for sender
	* @param[in] 	pSPIx: base address of SPI peripheral
    * @param[in]    pRxBuff: receive buffer that will contain the message
	* @param[in]	Len: length of buffer pRxBuff
    * @return		- blocking type API(while)
	*/
    void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuff, uint32_t Len){
        while(Len > 0){
            while (SPI_GetFlagStatus(pSPIx,SPI_RXNE_FLAG) == FLAG_RESET);

            if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
            {   // 16 bits receive
                *((uint16_t *)pRxBuff) = (uint16_t)pSPIx->DR;             // reads 16 bits(uint16) ok same as dff
                pRxBuff+=2;                                                // progress buffer & wait for next flag
                Len-=2;                                                    // decrease size of Len as 2 elements were read
            }
            else
            {   // 8 bits receive
                *pRxBuff = (uint8_t)pSPIx->DR;                            // reads 8 bits(uint8) ok same as dff
                pRxBuff++;                                                // progress buffer & wait for next flag
                Len--;                                                    // decrease size of Len as 1 element was read
            }
        }
        return;
    }

    /* @fn			- SPI_SendData_IT
	* @brief		- send message to receiver
	* @param[in] 	pSPIHandle: SPI handle(base address & configurations)
    * @param[in]    pTxBuff: transmit buffer that contains the message
	* @param[in]	Len: length of buffer pTxBuff
	* @return		- none
    * @note         - NON-blocking type API (interrupt)
	*/
    uint8_t SPI_SendData_IT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuff, uint32_t Len){
        uint8_t state = pSPIHandle->TxState;

        // check if already busy in receiving
        if( state != SPI_BUSY_IN_TX ){
            // 1. save msg + length in Handle
            pSPIHandle->pTxBuffer = pTxBuff;
            pSPIHandle->TxLen = Len;
            // 2. mark SPI state as busy, atomic transmition for SPI peripheral
            pSPIHandle->TxState = SPI_BUSY_IN_TX;
            // 3. EN TXEIE ctrl bit => interrupt when TXE flag is raised 
            pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_TXEIE);
            // 4. data transmition will be handled by the ISR code???????????????????????????????????????????????????????????????????
        }

        return state;
    }

    /* @fn			- SPI_ReceiveData_IT
	* @brief		- recieve data for sender
	* @param[in] 	pSPIHandle:  SPI handle(base address & configurations)
    * @param[in]    pRxBuff: receive buffer that will contain the message
	* @param[in]	Len: length of buffer pRxBuff
    * @note         - NON-blocking type API (interrupt)
	*/
    uint8_t SPI_ReceiveData_IT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuff, uint32_t Len){
        uint8_t state = pSPIHandle->RxState;
        
        // check if already busy in receiving
        if( state != SPI_BUSY_IN_RX ){
            // 1. save msg + length in Handle
            pSPIHandle->pRxBuffer = pRxBuff;
            pSPIHandle->RxLen = Len;
            // 2. mark SPI state as busy, atomic transmition for SPI peripheral
            pSPIHandle->RxState = SPI_BUSY_IN_RX;
            // 3. EN RXNIE ctrl bit => interrupt when RXNE flag is raised 
            pSPIHandle->pSPIx->CR2 |= ( 1 << SPI_CR2_RXNEIE);
            // 4. data transmition will be handled by the ISR code???????????????????????????????????????????????????????????????????
        }

        return state;
    }

	/* @fn			- SPI_IRQInterruptConfig
	* @brief		- configures the corresponding registers for setting up interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	EnORDi: ENABLE or DISSABLE macro
	* @return		- none
	*/
	void SPI_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi){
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

	/* @fn			- SPI_IRQPriorityConfig
	* @brief		- sets up the priority of the interupts
	* @param[in] 	IRQNum: interupt request number
	* @param[in]	IRQPrio: interupt request number priority
	* @return		- none
	*/
	void SPI_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPrio){
		uint8_t iprx = IRQNum / 4;
		uint8_t iprx_sect = IRQNum % 4;

		uint8_t shift = ( iprx_sect * 8 ) + ( 8 - NO_PR_BITS_IMPLEMENTED ); 
		*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFU << (iprx_sect * 8 + 4)); // clear old priority
		*(NVIC_PR_BASE_ADDR + iprx) |= IRQPrio << shift ;
	}

	/* @fn			- SPI_IRQHandling
	* @brief		- handles the IRQ
	* @param[in] 	pSPIHandle: SPI handle(base address & configurations)
	* @return		- none
	*/
    void SPI_IRQHandling(SPI_Handle_t *pSPIHandle){
        uint8_t flag,ctrlBit;

        // CHECK & HANDLE TXE ( tranmit buffer empty)
        flag = pSPIHandle->pSPIx->SR & ( 1 << SPI_SR_TXE);
        ctrlBit = pSPIHandle->pSPIx->CR2 & ( 1 << SPI_CR2_TXEIE); 
        if(flag && ctrlBit){ SPI_TXE_ITHandle(pSPIHandle);}
        
        // CHECK & HANDLE RXNE ( receive buffer full )
        flag = pSPIHandle->pSPIx->SR & ( 1 << SPI_SR_RXNE);
        ctrlBit = pSPIHandle->pSPIx->CR2 & ( 1 << SPI_CR2_RXNEIE); 
        if(flag && ctrlBit){ SPI_RXNE_ITHandle(pSPIHandle);}
        
        // CHECK & HANDLE OVR ( Overrun Error )
        flag = pSPIHandle->pSPIx->SR & ( 1 << SPI_SR_OVR);
        ctrlBit = pSPIHandle->pSPIx->CR2 & ( 1 << SPI_CR2_ERRIE); 
        if(flag && ctrlBit){ SPI_OVR_ITHandle(pSPIHandle);}

        // CHECK & HANDLE MOMF ( Master Mode Fault Event )
        // CHECK & HANDLE CRCERR ( CRC Error )
        // CHECK & HANDLE FRE ( ΤΙ format error )
    }

    /* ===== Extra APIs  ===== */
    
    /* @fn			- SPI_GetFlagStatus
	* @brief		- logical end to check if flag value is 1 or 0
	* @param[in] 	pSPIx: SPI peripheral base addresses
    * @param[in]    FlagName: macro name of flag
	* @return		- FLAG_SET or FLAG_RESET
    * @note         - none
	*/
    uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName){
        if(pSPIx->SR & FlagName)
            return FLAG_SET;
        return FLAG_RESET;
    }

    /* @fn			- PeripheralControl
	* @brief		- 0 or 1 SPE bit
	* @param[in] 	pSPIx: SPI peripheral base addresses
    * @param[in]    ENorDI: ENABLE or DISSABLE
	* @return		- FLAG_SET or FLAG_RESET
    * @note         - none
	*/
    void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
        if(ENorDI == ENABLE)
        {
            pSPIx->CR1 |= (1 << SPI_CR1_SPE);
        }
        else
        {
            pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
        }
    }

    /* @fn			- SPI_SSIConfig
	* @brief		- 0 or 1 SSI bit
	* @param[in] 	pSPIx: SPI peripheral base addresses
    * @param[in]    ENorDI: ENABLE or DISSABLE
	* @return		- none
    * @note         - none
	*/
    void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
        if(ENorDI == ENABLE)
        {
            pSPIx->CR1 |= (1 << SPI_CR1_SSI);
        }
        else
        {
            pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
        }
    }

    /* @fn			- SPI_SSOEConfig
	* @brief		- 0 or 1 SPE bit
	* @param[in] 	pSPIx: SPI peripheral base addresses
    * @param[in]    ENorDI: ENABLE or DISSABLE
	* @return		- none
    * @note         - none
	*/
    void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
        if(ENorDI == ENABLE)
        {
            pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
        }
        else
        {
            pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
        }
    }

    /* ===== Helper Functions ===== */

    static void SPI_TXE_ITHandle(SPI_Handle_t *pSPIHandle){
        if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
            {   // 16 bits transfer
                // make data register point to data of buffer
                pSPIHandle->pSPIx->DR = *((uint16_t *)pSPIHandle->pTxBuffer);           // reads 16 bits(uint16) ok same as dff
                pSPIHandle->pTxBuffer+=2;                                               // progress buffer by 2 elements
                // (uint16_t)pTxbuff++; same thing
                pSPIHandle->TxLen-=2;                                                   // decrease size of Len as 2 elements were read
            }
        else
            {   // 8 bits transfer ( DFF already set! )
                pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;                          // reads 16 bits(uint16) ok same as dff
                pSPIHandle->pTxBuffer++;                                                // progress buffer by 2 elements
                pSPIHandle->TxLen-- ;                                                   // decrease size of Len as 1 element was read
            }

        if(!pSPIHandle->TxLen)
        {   // LEN = 0 -> close SPI communication & inform app TX over
            SPI_CloseTransmition(pSPIHandle);
            SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);               // inform app that TX cover
        }
    }

    static void SPI_RXNE_ITHandle(SPI_Handle_t *pSPIHandle){
        if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
        {   // 16 bits transfer
            // make data register point to data of buffer
            *((uint16_t *)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;           // reads 16 bits(uint16) ok same as dff
            pSPIHandle->pRxBuffer+=2;                                               // progress buffer by 2 elements
            // (uint16_t)pTxbuff++; same thing
            pSPIHandle->RxLen-=2;                                                   // decrease size of Len as 2 elements were read
        }
        else
        {   // 8 bits transfer ( DFF already set! )
            *pSPIHandle->pRxBuffer = pSPIHandle->pSPIx->DR;                          // reads 16 bits(uint16) ok same as dff
            pSPIHandle->pRxBuffer++;                                                // progress buffer by 2 elements
            pSPIHandle->RxLen-- ;                                                   // decrease size of Len as 1 element was read
        }

        if(!pSPIHandle->RxLen)
        {   // LEN = 0 -> close SPI communication & inform app TX over
            SPI_CloseReception(pSPIHandle);
            SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_RX_CMPLT);               // inform app that RX over
        }
    }

    static void SPI_OVR_ITHandle(SPI_Handle_t *pSPIHandle){ 
        if( pSPIHandle->TxState != SPI_BUSY_IN_TX)
        {
            SPI_ClearOVRFlag(pSPIHandle->pSPIx);
        }        
        SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_CMPLT);               // inform app that TX over
    }

    void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx){
        uint8_t temp;
        temp = pSPIx->DR;
        temp = pSPIx->SR;
        (void)temp;
    }

    // close abruptly - transmition
    void SPI_CloseTransmition(SPI_Handle_t *pSPIHandle){
        pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_TXEIE);                           // disable txe flag
        pSPIHandle->pTxBuffer = NULL;                                               // reset values of handle
        pSPIHandle->TxLen = 0;
        pSPIHandle->TxState = SPI_READY;
    }
    
    // close abruptly - transmition
    void SPI_CloseReception(SPI_Handle_t *pSPIHandle){
        pSPIHandle->pSPIx->CR2 &= ~( 1 << SPI_CR2_RXNEIE);                          // disable rxne flag
        pSPIHandle->pRxBuffer = NULL;                                               // reset values of handle
        pSPIHandle->RxLen = 0;
        pSPIHandle->RxState = SPI_READY;
    }
    
    __attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t event){}
