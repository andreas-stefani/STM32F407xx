/*
 * smt32f407xx_spi_driver.h
 *
 *  Created on: Aug 20, 2026
 *  Author: Andreas Stefani
 */

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"

typedef struct{
    uint8_t SPI_DeviceMode;                 /**< @SPI_DEVICE_MODE */
    uint8_t SPI_BusConfig;                  /**< @SPI_BUS_CONFIG */
    uint8_t SPI_SCLKSpeed;                  /**< @SPI_SCLK_SPEED*/
    uint8_t SPI_DFF;                        /**< @SPI_DFF */
    uint8_t SPI_CPOL;                       /**< @SPI_CPOL< Clock polarity */
    uint8_t SPI_CPHA;                       /**< @SPI_CPHA */
    uint8_t SPI_SSM;                        /**< @SPI_SSM */
}SPI_Config_t;

typedef struct{
    SPI_RegDef_t *pSPIx;					/**< Base address of SPI peripheral (x = 1,2,3) */
    SPI_Config_t SPI_Config;                /**< Configuration setting of SPI peripheral */
    uint8_t *pTxBuffer;                     /**< Store Tx Buffer Address */
    uint8_t *pRxBuffer;                     /**< Store Rx Buffer Address */
    uint32_t TxLen;                          /**< Store Tx Length */
    uint32_t RxLen;                          /**< Store Rx Length */
    uint8_t TxState;                        /**< Store Tx State */
    uint8_t RxState;                        /**< Store Rx State */
}SPI_Handle_t;

/* ===== SPI macros ===== */
/* @SPI_DFF */
#define SPI_DFF_8BITS                           0
#define SPI_DFF_16BITS                          1

/* @SPI_SSM */
#define SPI_SSM_SW_DI                           0   // SSM = software slave management
#define SPI_SSM_SW_EN                           1                              

/* @SPI_SCLK_SPEED*/
#define SPI_SCLK_SPEEDD_DIV2                    0
#define SPI_SCLK_SPEEDD_DIV4                    1
#define SPI_SCLK_SPEEDD_DIV8                    2
#define SPI_SCLK_SPEEDD_DIV16                   3
#define SPI_SCLK_SPEEDD_DIV32                   4
#define SPI_SCLK_SPEEDD_DIV64                   5
#define SPI_SCLK_SPEEDD_DIV128                  6
#define SPI_SCLK_SPEEDD_DIV256                  7

/* @SPI_DEVICE_MODE */
#define SPI_DEVICE_MODE_SLAVE                   0
#define SPI_DEVICE_MODE_MASTER                  1

/* @SPI_BUS_CONFIG */
#define SPI_BUS_CONFIG_FD                       1   // Full Duplex = bidirectional + simultaneousl data transfer 
#define SPI_BUS_CONFIG_HD                       2   // Half Duplex = one direction at a time + change mode ( recieve/send)
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY           3   // Simplex RxOnly = bidirectional BUT only recieve (Master)
// TXONLY does not exist as SCLK is only produced when Master is sending data over MOSI

/* @SPI_CPOL */
#define SPI_CPOL_LOW                            0   // idle clk state = 0
#define SPI_CPOL_HIGH                           1   // idle clc state = 1

/* @SPI_CPHA */
#define SPI_CPHA_LOW                            0   // first edge is data capture
#define SPI_CPHA_HIGH                           1   // second edge is data capture

/* SPI flags */
#define FLAG_RESET                              0
#define FLAG_SET                                1
#define SPI_TXE_FLAG                            (1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG                           (1 << SPI_SR_RXNE)
#define SPI_BSY_FLAG                            (1 << SPI_SR_BSY)

/* SPI application states */
#define SPI_READY                               0
#define SPI_BUSY_IN_TX                          1
#define SPI_BUSY_IN_RX                          2

/* Possible SPI Application Events */
#define SPI_EVENT_TX_CMPLT                      1
#define SPI_EVENT_RX_CMPLT                      2
#define SPI_EVENT_OVR_CMPLT                     3

#define __weak                                  __attribute__((weak))

/* ===== APIs Supported by this driver ===== */
// init - deinit
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_Handle_t *pSPIHandle);

// peripheral clock setup
void SPI_PeriphClkCtrl(SPI_RegDef_t *pSPIx, uint8_t EnORDi);

// data send & recieve - blocking
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuff, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuff, uint32_t Len);

// data send & recieve - NON BLOCKING
uint8_t SPI_SendData_IT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuff, uint32_t Len);
uint8_t SPI_ReceiveData_IT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuff, uint32_t Len);

// handle interrupts
void SPI_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi);
void SPI_IRQPriorityConfig( uint8_t IRQNum, uint32_t IRQPrio);
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

// en / dis spi peripheral
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

// control SSI bit
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

// control SSOE bit
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmition(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx, uint32_t FlagName);

// application callback
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t event);

#endif // #ifndef INC_STM32F407XX_SPI_DRIVER_H_
