#include "main.h"
#include <stdint.h>
#define GPOA_BASE_ADRR 0x40020000
#define GPOD_BASE_ADRR 0x40020C00
#define EXTI_BASE_ADDR 0x40013C00
#define ISER0_ADDR 0xE000E100
void led_init(){
    __HAL_RCC_GPIOD_CLK_ENABLE();
    uint32_t* GPIOD_MODER = (uint32_t*)(GPOD_BASE_ADRR + 0x00);
    *GPIOD_MODER &= ~(0b11 << 24);
    *GPIOD_MODER |=  (0b01 << 24);

    *GPIOD_MODER &= ~(0b11 << 28);
    *GPIOD_MODER |=  (0b01 << 28);
}
void led_control_green(int led_state){
	uint32_t* GPIOD_ODR = (uint32_t*)(GPOD_BASE_ADRR + 0x14);
	if(led_state == 1){
		*GPIOD_ODR |= ( 1 << 12);
	}
	else if(led_state == 0){
		*GPIOD_ODR &= ~( 1 << 12);
	}
}
int main(){
	HAL_Init();
	led_init();
	while(1){
		led_control_green(1);
		HAL_Delay(1000);
		led_control_green(0);
		HAL_Delay(1000);
	}
	return 0;
}
