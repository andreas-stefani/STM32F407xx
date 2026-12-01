
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>
/*
 * 007_SPI_TXONLY_ARDUINO.c
 *
 * This program is used to test the functionallity of Tx and how we can 
 * transmit data from Master(SMT32F407xx) to Slave(Arduino).
 * 
 * We use a Voltage Regulator to connect the MISO,MOSI, SCLK and NSS between
 * the 2 MCUs because the Arduino High/Low threshholds are higher Volts(5V)
 * than the SMT32F407xx(3.3V). 
 * Theoretically they can be connected but it may cause damage to the SMT32F07xx pins.
 * 
 * WHEN SSM = 0 (HW SM) and SPE=1 (Peripheral Control Register -> turns on SPI) 
 * the line between NSS(M) -----> SS(S) is AUTOMATICALY pulled to 
 * GND(output=0), internally.
 * 
 * WHEN SSM = 1 (SW SM) NSS output = 1.
 * 
 -------------------------------------------------------------------------------
 | (+) SSM=0 (HWSM) SSOE = 1 (slave select output enable) AND user set SPE = 1 |
 |  => NSS pulled to ground, and stays that way until SPE = 0.                 | 
 -------------------------------------------------------------------------------
 * 
 *
 * Created on: Aug 21, 2026
 * Author: Andreas Stefani
 */

 /* PB12 = SPI2_NSS
    PB13 = SPI2_SCLK
    PB14 = SPI2_MISO
    PB15 = SPI2_MOSI

    ALT FUNC MODE = 5 */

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

    // // MISO
    // SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
    // GPIO_Init(&SPIPins);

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

int main(){

    SPI_GPIOInits();
    SPI2_GPIOInits();
    BTN_Init();

    //SPI_SSIConfig(SPI2, ENABLE); // only for ssm
    SPI_SSOEConfig(SPI2, ENABLE);

    while(1){
        // BTN = PRESSED -> func return 1
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));

        dellay();

        // enable SPI2 peripheral using SPE register ( 0 = SPI OFF[default], 1 = SPI ON)
        SPI_PeripheralControl(SPI2, ENABLE);

        char usr_data[] = "H E L L O W O R L D !";
        
        // 1. Send NO of bytes information => so slave know how much to read/expect
        uint8_t dataLen = strlen(usr_data);
        SPI_SendData(SPI2,&dataLen, 1);
        //2. Send the data
        SPI_SendData(SPI2,(uint8_t *)usr_data, strlen(usr_data));
        
        // 1. Confirm SPI is not busy
        while(SPI_GetFlagStatus(SPI2,SPI_BSY_FLAG));
        // 2. Disable the SPI peripheral
        SPI_PeripheralControl(SPI2, DISABLE);
    }

    return 0;
} 
