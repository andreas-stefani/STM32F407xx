
#include "stm32f407xx_gpio_driver.h"
/*
 * 003_LED_BTN_EXT.c
 *
 * BTN(A---PB12, B----GND) and LED to PA14 + internal pull up resistor
 * - nutral: little current straight to PB12 => reads 1
 * - pressed: curent has where to flow - GND, so no current for PB12 to read => reads 0
 * 
 * Created on: Aug 18, 2026
 * Author: Andreas Stefani
 */

#define BTN_PRESSED 0  

void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

int main(void){

    GPIO_Handle_t GPIOLed;

    GPIOLed.pGPIOx = GPIOA;
    GPIOLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;         // The LED is connected to GPIO port D, pin number 12
    GPIOLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;            // mode of GPIO port is output
    GPIOLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;          // dc
    GPIOLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;          // push-pull reistor
    GPIOLed.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;   // dc

    GPIO_PeriphClkCtrl(GPIOLed.pGPIOx , ENABLE);
    GPIO_Init(&GPIOLed);                                             // enable peripheral clock & initialize

    GPIO_Handle_t GPIOBtn = {0};

    GPIOBtn.pGPIOx = GPIOB;
    GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;         // The btn is connected to GPIO port A, pin number 0
    GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;            // mode of GPIO port is output
    GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;          // dc
    GPIOBtn.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_PU;  // already included inside the board(PD)

    GPIO_PeriphClkCtrl(GPIOBtn.pGPIOx , ENABLE);
    GPIO_Init(&GPIOBtn);                                             // enable peripheral clock & initialize

    while (1)
    {   
        // if BTN pressed
        if(GPIO_ReadFromInputPin(GPIOBtn.pGPIOx,GPIOBtn.GPIO_PinConfig.GPIO_PinNumber) == BTN_PRESSED)
        {   
            // LED toggle ( if on -> off, if off_on)
            GPIO_ToggleOutputPin(GPIOLed.pGPIOx, GPIOLed.GPIO_PinConfig.GPIO_PinNumber);
        }
        dellay();
    }
    
    return 0;
}
