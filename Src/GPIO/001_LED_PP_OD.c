
#include "stm32f407xx_gpio_driver.h"
/*
 * 001_LED_pp_od.c
 *
 * This program uses one of the board's LEDs to test out the drivers that were created.
 * 
 * Created on: Aug 17, 2026
 * Author: Andreas Stefani
 */


void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

int main (void){

    GPIO_Handle_t GPIOLed;

    GPIOLed.pGPIOx = GPIOD;
    GPIOLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;         // The LED is connected to GPIO port D, pin number 12
    GPIOLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;            // mode of GPIO port is output
    GPIOLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_VH;          // dc
    GPIOLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;          // push-pull reistor
    GPIOLed.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;   // dc

    GPIO_PeriphClkCtrl(GPIOLed.pGPIOx , ENABLE);
    GPIO_Init(&GPIOLed);                                             // enable peripheral clock & initialize


    GPIO_Handle_t GPIOLed2;

    GPIOLed2.pGPIOx = GPIOD;
    GPIOLed2.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;         // The LED is connected to GPIO port D, pin number 13
    GPIOLed2.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;            // mode of GPIO port is output
    GPIOLed2.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_VH;          // dc
    GPIOLed2.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_OD;          // open-drain reistor
    GPIOLed2.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_PU;     // CARE NOW IF NOT ON CANNOT TURN ON LED. pull up to work against GROUND

    // high resistance in pull up resistor(40KΩ) => barely on, TO INCREASE its light we can attach an external +VDD with a smaller
    // resistor (470Ω) and keep GPIO_PinPuPadControl = GPIO_PUPD_NONE PUPD_NONE, so that more current passes through ergo more light.

    GPIO_PeriphClkCtrl(GPIOLed2.pGPIOx , ENABLE);
    GPIO_Init(&GPIOLed2);                                             // enable peripheral clock & initialize

    while (1)
    {
        GPIO_ToggleOutputPin(GPIOLed2.pGPIOx, GPIOLed2.GPIO_PinConfig.GPIO_PinNumber);
        dellay();
    }
    
    return 0;
}
