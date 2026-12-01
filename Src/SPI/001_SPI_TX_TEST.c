
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>
/*
 * 005_SPI_TX_TEST.c
 *
 * This program is used to test the functionallity of Tx and how we can 
 * transmit data from Master to the outside world.
 * 
 * Created on: Aug 21, 2026
 * Author: Andreas Stefani
 */

 /* PB12 = SPI2_NSS
    PB13 = SPI2_SCLK
    PB14 = SPI2_MISO
    PB15 = SPI2_MOSI

    ALT FUNC MODE = 5 */

void SPI_GPIOInits(){
    GPIO_Handle_t SPIPins;

    SPIPins.pGPIOx = GPIOB;
    SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    SPIPins.GPIO_PinConfig.GPIO_PinAltFuncMode = 5;
    SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;
    SPIPins.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;
    SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;

    // // NSS
    // SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    // GPIO_Init(&SPIPins);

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
    SPI2Handle.SPI_Config.SPI_SCLKSpeed = SPI_SCLK_SPEEDD_DIV2;         // 8MHz
    SPI2Handle.SPI_Config.SPI_DFF = SPI_DFF_8BITS;
    SPI2Handle.SPI_Config.SPI_CPOL = SPI_CPOL_LOW;
    SPI2Handle.SPI_Config.SPI_CPHA = SPI_CPHA_LOW;
    SPI2Handle.SPI_Config.SPI_SSM = SPI_SSM_SW_EN;

    SPI_Init(&SPI2Handle);
}

int main(){

    SPI_GPIOInits();
    SPI2_GPIOInits();

    // SSM = 1 & SSI = 1 bc it causes a fault! ok!
    // NSS-->+Vdd internally => avoid the fault
    SPI_SSIConfig(SPI2, ENABLE);

    // enable SPI2 peripheral using SPE register ( 0 = SPI OFF[default], 1 = SPI ON)
    SPI_PeripheralControl(SPI2, ENABLE);

    char usr_data[] = "H E L L O W O R L D !";
    
    SPI_SendData(SPI2,(uint8_t *)usr_data, strlen(usr_data));
    
    // 1. ensure SPI is not busy
    while(SPI_GetFlagStatus(SPI2,SPI_BSY_FLAG));
    // 2. Disable the SPI peripheral
    SPI_PeripheralControl(SPI2, DISABLE);
    
    while(1);

    return 0;
}
