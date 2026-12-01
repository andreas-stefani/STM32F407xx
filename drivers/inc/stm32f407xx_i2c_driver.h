/*
 * stm32f407xx_i2c_driver.h
 *
 *  Created on: Aug 17, 2026
 *  Author: Andreas Stefani 
 */
#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"

typedef struct
{
    uint32_t I2C_SCLSpeed;                  /**< @SCLSpeed */
    uint8_t I2C_DeviceAddr;                 
    uint8_t I2C_ACKControl;                 /**< @ACKControll */
    uint16_t I2C_FMDutyCycle;               /**< @FMDutyCycle */
}I2C_Config_t;

typedef struct
{
    I2C_RegDef_t *pI2Cx;
    I2C_Config_t I2C_Config;
    uint8_t *pTxBuffer;
    uint8_t *pRxBuffer;
    uint32_t TxLen;
    uint32_t RxLen;
    uint8_t TxRxState;                      /**< @ApplicationState */
    uint8_t slaveAddr;
    uint32_t RxSize;
    uint8_t Sr;
}I2C_Handle_t;

/* @SCLSpeed */
#define I2C_SCLSpeed_SM                         100000
#define I2C_SCLSpeed_FM2K                       200000
#define I2C_SCLSpeed_FM4K                       400000

/* @ACKControl */
#define I2C_ACKControl_EN                       1
#define I2C_ACKControl_DIS                      0

/* @FMDutyCycle */
#define I2C_FMDutyCycle_2                       0
#define I2C_FMDutyCycle_16_9                    1

/* @ApplicationState */
#define I2C_READY                               0
#define I2C_BUSY_IN_RX                          1
#define I2C_BUSY_IN_TX                          2

/* I2C flags */
#define FLAG_RESET                              0
#define FLAG_SET                                1

/* Sr macros */
#define I2C_SR_DIS                              0
#define I2C_SR_EN                               1

#define I2C_ERROR_BERR                          3
#define I2C_ERROR_ARLO                          4
#define I2C_ERROR_AF                            5
#define I2C_ERROR_OVR                           6
#define I2C_ERROR_TIMEOUT                       7


/* I2C flags */
/* I2C SR1 flags */
#define I2C_FLAG_SB                             (1 << I2C_SR1_SB)
#define I2C_FLAG_ADDR                           (1 << I2C_SR1_ADDR)
#define I2C_FLAG_BTF                            (1 << I2C_SR1_BTF)
#define I2C_FLAG_ADD10                          (1 << I2C_SR1_ADD10)
#define I2C_FLAG_STOPF                          (1 << I2C_SR1_STOPF)
#define I2C_FLAG_RXNE                           (1 << I2C_SR1_RXNE)
#define I2C_FLAG_TXE                            (1 << I2C_SR1_TXE)
#define I2C_FLAG_BERR                           (1 << I2C_SR1_BERR)
#define I2C_FLAG_ARLO                           (1 << I2C_SR1_ARLO)
#define I2C_FLAG_AF                             (1 << I2C_SR1_AF)
#define I2C_FLAG_OVR                            (1 << I2C_SR1_OVR)
#define I2C_FLAG_PECERR                         (1 << I2C_SR1_PECERR)
#define I2C_FLAG_TIMEOUT                        (1 << I2C_SR1_TIMEOUT)
#define I2C_FLAG_SMBALERT                       (1 << I2C_SR1_SMBALERT)

/* ===== APIs Supported by this driver ===== */
// init - deinit
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_Handle_t *pI2CHandle);

// peripheral clock setup
void I2C_PeriphClkCtrl(I2C_RegDef_t *pI2Cx, uint8_t EnORDi);

// blocking mode
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr);

// NON blocking mode ( interrupt )
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuff, uint32_t Len, uint8_t slaveAddr, uint8_t Sr);

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);

// handle interrupts
void I2C_IRQInterruptConfig(uint8_t IRQNum, uint8_t EnORDi);
void I2C_IRQPriorityConfig(uint8_t IRQNum, uint32_t IRQPrio);
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);

// control apis
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t ENorDI);
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);
void I2C_ACKManage(I2C_Handle_t *pI2CHandle, uint8_t EnORDi);

// application callback
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t event);

#endif  // INC_STM32F407XX_I2C_DRIVER_H_