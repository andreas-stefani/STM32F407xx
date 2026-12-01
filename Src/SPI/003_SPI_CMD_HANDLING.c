
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>
/*
 * 007_SPI_CMD_HANDLING.c
 *
 * This program, represents a Master Slave SPI protocol example, with SMT32F407xx as the Master and an Arduino UNO
 * as the slave. 
 * Whenever the button is pressed, in sequence, it sends the commands specified in corespoding order:
 * 1. COMMAND_LED_CTRL <pin no> <EN/DIS>
 * ENABLES/DISABLES pin X
 * 2. COMMAND_SENSOR_READ <apin no>
 * Slave reads from apin X and sends read value to Master
 * 3. COMMAND_LED_READ <pin no> 
 * Slave reads value of pin X and sends read value to Master
 * 4. COMMAND_PRINT <len> <msg>
 * Slave recieves length + message and prints it over Serial Port
 * 5. COMMAND_ID_READ 
 * Slave returns 10 bytes of board id string
 *
 * Created on: Aug 24, 2026
 * Author: Andreas Stefani
 */

 /* PB12 = SPI2_NSS
    PB13 = SPI2_SCLK
    PB14 = SPI2_MISO
    PB15 = SPI2_MOSI

    ALT FUNC MODE = 5 */

// command codes 
#define COMMAND_LED_CTRL                         0x50
#define COMMAND_SENSOR_READ                      0x51
#define COMMAND_LED_READ                         0x52
#define COMMAND_PRINT                            0x53
#define COMMAND_ID_READ                          0x54

#define LED_ON                                   1
#define LED_OFF                                  0

// arduino analog pins
#define ANALOG_PIN0                              0 
#define ANALOG_PIN1                              1 
#define ANALOG_PIN2                              2 
#define ANALOG_PIN3                              3 
#define ANALOG_PIN4                              4 

// arduino LED
#define LED_PIN                                  9


void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

void SPI_GPIOInits(){
    GPIO_Handle_t SPIPins;

    SPIPins.pGPIOx = GPIOB;
    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFuncMode = 5;
    SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;
    SPIPins.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;
    SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;

    // NSS
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    GPIO_Init(&SPIPins);

    // SCLK
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
    GPIO_Init(&SPIPins);

    // MISO
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
    GPIO_Init(&SPIPins);

    // MOSI
    SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
    GPIO_Init(&SPIPins);
}

void SPI2_GPIOInits(){
    SPI_Handle_t SPI2Handle;

    SPI2Handle.pSPIx = SPI2;
    SPI2Handle.SPI_Config.SPI_BusConfig = SPI_BUS_CONFIG_FD;
    SPI2Handle.SPI_Config.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI2Handle.SPI_Config.SPI_SCLKSpeed = SPI_SCLK_SPEEDD_DIV8;         // 8MHz
    SPI2Handle.SPI_Config.SPI_DFF = SPI_DFF_8BITS;
    SPI2Handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
    SPI2Handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
    SPI2Handle.SPI_Config.SPI_SSM = SPI_SSM_SW_DI;                      // HW slave management

    SPI_Init(&SPI2Handle);
}

void BTN_Init(){

    GPIO_Handle_t GPIOBtn = {0};

    GPIOBtn.pGPIOx = GPIOA;
    GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;         // The btn is connected to GPIO port A, pin number 0
    GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;            // mode of GPIO port is output
    GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;          // dc
    GPIOBtn.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;  // already included inside the board(PD)

    GPIO_Init(&GPIOBtn);                                             // enable peripheral clock & initialize
}

uint8_t SPI_VerifyResponse(uint8_t ACKorNACK){
    if(ACKorNACK == 0xF5){
        // ACK
        return 1;
    }
    // NACK
    return 0;
}

int main(){

    SPI_GPIOInits();
    SPI2_GPIOInits();
    BTN_Init();
    SPI_SSOEConfig(SPI2, ENABLE);

    while(1){
// ============ (A) CMD_LED_CTRL <pin no> <value> ============
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));
        dellay();
        SPI_PeripheralControl(SPI2, ENABLE);
{
        uint8_t commandCode = COMMAND_LED_CTRL;
        // SEND COMMAND CODE
        SPI_SendData(SPI2, &commandCode, 1);
        // dummy read to clear RXNE
        uint8_t dummyRead;
        SPI_ReceiveData(SPI2, &dummyRead, 1);
        // 2.dummyWrite to get ACK/NACK, 1 byte (DDF = 0)
        uint8_t dummyWrite = 0x67;
        SPI_SendData(SPI2, &dummyWrite, 1);
        // 3. Receive ACK/NACK
        uint8_t ackByte;
        SPI_ReceiveData(SPI2, &ackByte, 1);
        
        uint8_t args[2];
        // 4. if ACK (1)
        if(SPI_VerifyResponse(ackByte))
        {
            //  <pin no>
            args[0] = LED_PIN; 
            //  <value>
            args[1] = LED_ON;
            // send data, read back a dummy byte for each (else next command reads them)
            for(uint8_t i = 0; i < 2; i++){
                SPI_SendData(SPI2, &args[i], 1);
                SPI_ReceiveData(SPI2, &dummyRead, 1);
            }
        }
        // if NACK (0)
        else { /*handle errororo OR read>!!>>>!>!>>>*/}
}
// ============ (B) CMD_SENSOR_READ <analog pin no> ============
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));
        dellay();
{
        uint8_t commandCode = COMMAND_SENSOR_READ;
        // SEND COMMAND CODE
        SPI_SendData(SPI2, &commandCode, 1);
        // 1. dummy read to clear RXNE
        uint8_t dummyRead;
        SPI_ReceiveData(SPI2, &dummyRead, 1);
        // 2.dummyWrite to get ACK/NACK, 1 byte (DDF = 0)
        uint8_t dummyWrite = 0x67;
        SPI_SendData(SPI2, &dummyWrite, 1);
        // 3. Receive ACK/NACK
        uint8_t ackByte;
        SPI_ReceiveData(SPI2, &ackByte, 1);
        
        uint8_t args[2];
        // 4. if ACK (1)
        if(SPI_VerifyResponse(ackByte))
        {
            //  <pin no>
            args[0] = ANALOG_PIN0;
            // send data
            SPI_SendData(SPI2, args, 1);
            // dummy read 
            SPI_ReceiveData(SPI2, &dummyRead, 1);
            dellay();
            // dummy write (to get response)
            SPI_SendData(SPI2, &dummyWrite, 1);
            // 5. Read response from slave
            uint8_t analog_response;
            SPI_ReceiveData(SPI2,&analog_response,1);
        }
        // if NACK (0)
        else
        { /* handle errororo OR read>!!>>>!>!>>> */ }

}
// ============ (C) CMD_LED_READ <pin no> ============
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));
        dellay();
{
        uint8_t commandCode = COMMAND_LED_READ;
        // SEND COMMAND CODE
        SPI_SendData(SPI2, &commandCode, 1);
        // 1. dummy read to clear RXNE
        uint8_t dummyRead;
        SPI_ReceiveData(SPI2, &dummyRead, 1);

        // 2.dummyWrite to get ACK/NACK, 1 byte (DDF = 0)
        uint8_t dummyWrite = 0x67;
        SPI_SendData(SPI2, &dummyWrite, 1);
        // 3. Receive ACK/NACK
        uint8_t ackByte;
        SPI_ReceiveData(SPI2, &ackByte, 1);
        
        uint8_t args[2];
        // 4. if ACK (1)
        if(SPI_VerifyResponse(ackByte))
        {
            //  <pin no>
            args[0] = LED_PIN;
            // send data
            SPI_SendData(SPI2, args, 1);
            // dummy read
            SPI_ReceiveData(SPI2, &dummyRead, 1);

            dellay();

            // dummy write (to get response)
            SPI_SendData(SPI2, &dummyWrite, 1);
            // 5. Read response from slave
            uint8_t led_response;
            SPI_ReceiveData(SPI2,&led_response,1);
        }
        // if NACK (0)
        else
        { /* handle errororo OR read>!!>>>!>!>>> */ }

}
// ============ (D) CMD_PRINT <len> <msg> ============
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));
        dellay();
{
        char usr_data[] = "Hello World!";
        uint8_t dataLen = strlen(usr_data);

        uint8_t commandCode = COMMAND_PRINT;
        // SEND COMMAND CODE
        SPI_SendData(SPI2, &commandCode, 1);
        // 1. dummy read to clear RXNE
        uint8_t dummyRead;
        SPI_ReceiveData(SPI2, &dummyRead, 1);

        // 2.dummyWrite to get ACK/NACK, 1 byte (DDF = 0)
        uint8_t dummyWrite = 0x67;
        SPI_SendData(SPI2, &dummyWrite, 1);
        // 3. Receive ACK/NACK
        uint8_t ackByte;
        SPI_ReceiveData(SPI2, &ackByte, 1);
        
        // 4. if ACK (1)
        if(SPI_VerifyResponse(ackByte))
        {
            // send data, read back a dummy byte for each (else next command reads them)
            SPI_SendData(SPI2, &dataLen, 1);
            SPI_ReceiveData(SPI2, &dummyRead, 1);
            for(uint8_t i = 0; i < dataLen; i++){
                SPI_SendData(SPI2, (uint8_t*)&usr_data[i], 1);
                SPI_ReceiveData(SPI2, &dummyRead, 1);
            }
        }
        // if NACK (0)
        else
        { /* handle errororo OR read>!!>>>!>!>>> */ }
}
// ============ (E) CMD_ID_READ ============
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));
        dellay();
{
        uint8_t commandCode = COMMAND_ID_READ;
        // SEND COMMAND CODE
        SPI_SendData(SPI2, &commandCode, 1);
        // 1. dummy read to clear RXNE
        uint8_t dummyRead;
        SPI_ReceiveData(SPI2, &dummyRead, 1);

        // 2.dummyWrite to get ACK/NACK, 1 byte (DDF = 0)
        uint8_t dummyWrite = 0x67;
        SPI_SendData(SPI2, &dummyWrite, 1);
        // 3. Receive ACK/NACK
        uint8_t ackByte;
        SPI_ReceiveData(SPI2, &ackByte, 1);
        
        // 4. if ACK (1)
        if(SPI_VerifyResponse(ackByte))
        {
            dellay();
            // 5. Read board id: dummy write 1 byte, receive 1 byte, 10 times
            uint8_t boardID[10];
            for(uint8_t i = 0; i < 10; i++){
                SPI_SendData(SPI2, &dummyWrite, 1);
                SPI_ReceiveData(SPI2, &boardID[i], 1);
            }
        }
        // if NACK (0)
        else
        { /* handle errororo OR read>!!>>>!>!>>> */ }
}
        // 1. Confirm SPI is not busy
        while(SPI_GetFlagStatus(SPI2,SPI_BSY_FLAG));
        // 2. Disable the SPI peripheral
        SPI_PeripheralControl(SPI2, DISABLE);
    }
    return 0;
} 
