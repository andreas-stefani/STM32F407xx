/*
 * main.c
 *
 *  Created on: Aug 18, 2026
 *      Author: User
 */
#include "stm32f407xx_gpio_driver.h"

int main(void){
	return 0;
}

void EXTI0_IRQHandler(void)
{
	// ( PIN NUMBER )
	GPIO_IRQHandling(0);
}
