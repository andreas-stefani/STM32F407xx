#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>
/*
 * 001_MASTER_TX_TESTING.c
 *
 * This program, represents a Master Slave I2Cprotocol example, with SMT32F407xx as the Master and an Arduino UNO
 * as the slave. 
 * STM32 sends data over I2C to Arduino and then the receiver prints the data.
 *
 * Created on: Aug 26, 2026
 * Author: Andreas Stefani
 */

 /* PB6 = SCL
    PB7 = SDA
    ALT FUNC MODE = 4
 */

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

I2C_Handle_t I2C1Handle;
#define SLAVE_ADDR                               0x68U
#define MY_ADDR                                  0x67U
uint8_t data[] = "0x67";

void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

void I2C1_GPIOInits(){
    GPIO_Handle_t I2C1Pins;

    I2C1Pins.pGPIOx = GPIOB;
    I2C1Pins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2C1Pins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_OD;
    I2C1Pins.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_PU;
    I2C1Pins.GPIO_PinConfig.GPIO_PinAltFuncMode = 4;
    I2C1Pins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;

    // SCL
    I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
    GPIO_Init(&I2C1Pins);

    // SDA
    I2C1Pins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
    GPIO_Init(&I2C1Pins);
}

void I2C1_Inits(void){
    I2C1Handle.pI2Cx = I2C1;
    I2C1Handle.I2C_Config.I2C_ACKControl = I2C_ACKControl_EN;
    I2C1Handle.I2C_Config.I2C_DeviceAddr = MY_ADDR;
    I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FMDutyCycle_2; // dont care
    I2C1Handle.I2C_Config.I2C_SCLSpeed = I2C_SCLSpeed_SM;
    
    I2C_Init(&I2C1Handle);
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
    // pin inits
    I2C1_GPIOInits();

    // peripheral configuration
    I2C1_Inits();

    // button init
    BTN_Init();

    // ENABLE I2C peripheral 
    I2C_PeripheralControl(I2C1,ENABLE);
    while(1){
        // when button is pressed
        while(!(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0)));

        dellay();

        // master send data to slave
        I2C_MasterSendData(&I2C1Handle, data, strlen((char*)data), SLAVE_ADDR, I2C_SR_DIS); 
    }   
    return 0;
} 
