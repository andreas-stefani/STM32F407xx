#include <string.h>
#include "stm32f407xx_gpio_driver.h"
/*
 * 004_BTN_INTERUPT.c
 *
 * In this program, we utilize the newly created EXTI APIs to create a test program for a button,
 * where instead of acting as an input, it causes an interupt.
 * 
 * So, additionally to all of the setting up thats required for the 2 GPIO pins of LED and BTN,
 * we have to configure th IRQ, to properly handle this interupt, cause by BTN.
 * 
 * Created on: Aug 18, 2026
 * Author: Andreas Stefani
 */

#define BTN_PRESSED 0  

void dellay(void){
    for(uint32_t i = 0; i < 500000; i++);
}

int main(void){
    // LED config, 
    GPIO_Handle_t GPIO_Led, GPIO_Btn;

    // initialize EVERY value of these to 0 to avoid errors
    memset(&GPIO_Led,0,sizeof(GPIO_Handle_t));
    memset(&GPIO_Btn,0,sizeof(GPIO_Handle_t));

    GPIO_Led.pGPIOx = GPIOD;
    GPIO_Led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;        
    GPIO_Led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;     
    GPIO_Led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;         
    GPIO_Led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;         
    GPIO_Led.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_NONE;

    GPIO_PeriphClkCtrl(GPIO_Led.pGPIOx , ENABLE);
    GPIO_Init(&GPIO_Led);                                         

    // BTN config

    GPIO_Btn.pGPIOx = GPIOD;
    GPIO_Btn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;  
    GPIO_Btn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;             // mode of GPIO port is INTERUPT FALLING TRIGGER
    GPIO_Btn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OSPEED_H;
    GPIO_Btn.GPIO_PinConfig.GPIO_PinPuPadControl = GPIO_PUPD_PU;     

    GPIO_PeriphClkCtrl(GPIO_Btn.pGPIOx , ENABLE);
    GPIO_Init(&GPIO_Btn);                                          

    // IRQ config
    GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, IRQ_NVIC_PRI15);
    GPIO_IRQInterruptConfig(IRQ_NO_EXTI9_5, ENABLE);

    while(1);
}

void EXTI9_5_IRQHandler(void)
{   
    dellay();
    GPIO_IRQHandling(GPIO_PIN_NO_5);
    // FUNCTION SO I CANT REFFERENCE THE GPIO_BTNNNNN!Q #RWFAKJ:SSSSSSSSSSSSSSSSSSSSSSSSQ
    GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_12);
}
