#include "main.h"
#include <stdint.h>
#define GPIOA_BASE_ADRR 0x40020000
#define GPOD_BASE_ADRR 0x40020C00
#define EXTI_BASE_ADDR 0x40013C00
#define ISER0_ADDR 0xE000E100
void button_init(){
	// PA0 in input mode;
	__HAL_RCC_GPIOA_CLK_ENABLE();
	uint32_t* GPIOA_MODER = (uint32_t*)(GPIOA_BASE_ADRR + 0x00);
	*GPIOA_MODER &= ~(0b11 << 0);
}
int button_get_state(){
	uint32_t* GPIOA_IDR = (uint32_t*)(GPIOA_BASE_ADRR + 0x10);
	int button_state;
	if(((*GPIOA_IDR >> 0) & 0b1) == 1){
		button_state = 1;
	}
	else if(((*GPIOA_IDR >> 0) & 0b1) == 0){
		button_state = 0;
	}
	return button_state;
}
#define RESET_HANDLER_ADDR_APP2 0x08008004 // App2 reset vector entry
#define RESET_HANDLER_ADDR_APP1 0x08004004 // App1 reset vector entry
int main(){
	HAL_Init();
	button_init();
	uint32_t* px = NULL;
	void (*pf)() = NULL;
	while(1){
		if(button_get_state() == 1){
			// run App1;
			px = RESET_HANDLER_ADDR_APP1;
		}
		else{
			px = RESET_HANDLER_ADDR_APP2;
		}
		pf = *px; // Load the selected application's reset handler.
		pf();
	}
}
