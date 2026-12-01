/*
hello i am led 
hello i am button
if button press 
    make led light
else if button no press
    make led no light
if at any point button is press led is on and also if at any point button is not pressed led off

nvm mr button and mr led it seems that you not work llike this
what
what
yes you work as when push mr button mr led go on and when push mr button again mr led go off
oh ok
oh ok
okay great so yeah so
so this is it guys
thank you so much 
*/

/*
 * 002_LED_AND_BUTTON.c
 *
 * if BTN pressed toggle on/off led 
 * Created on: Aug 17, 2026
 * Author: Andreas Stefani
 */

#include "stm32f407xx_gpio_driver.h"

#define BTN_PRESSED 1   // on board button equiped with a pull UP ressistor so pressing it results in HIGH(BECAUSE PULL UUUUUUUUUP)
void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

int main(void){

    GPIO_Handle_t GPIOLed;

    GPIOLed.pGPIOx = GPIOD;
    GPIOLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;         // The LED is connected to GPIO port D, pin number 12
    GPIOLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;            // mode of GPIO port is output
    GPIOLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_VH;          // dc
    GPIOLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;          // push-pull reistor
    GPIOLed.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;   // dc

    GPIO_PeriphClkCtrl(GPIOLed.pGPIOx , ENABLE);
    GPIO_Init(&GPIOLed);                                             // enable peripheral clock & initialize

    GPIO_Handle_t GPIOBtn = {0};

    GPIOBtn.pGPIOx = GPIOA;
    GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;         // The btn is connected to GPIO port A, pin number 0
    GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;            // mode of GPIO port is output
    GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;          // dc
    GPIOBtn.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;  // already included inside the board(PD)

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
