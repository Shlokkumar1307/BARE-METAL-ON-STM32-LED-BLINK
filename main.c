#include <stdint.h>

#define PERIPH_BASE	0x40000000UL
#define AHB1PERIPH_BASE		(PERIPH_BASE + 0X00020000UL)

#define RCC_BASE	(AHB1PERIPH_BASE + 0x3800UL)
#define GPIOC_BASE	(AHB1PERIPH_BASE + 0x0800UL)

#define RCC_AHB1ENR 	(*(volatile uint32_t *)(RCC_BASE + 0x30UL))

#define GPIOC_MODER	(*(volatile uint32_t *)(GPIOC_BASE + 0x00UL))

#define GPIOC_ODR	(*(volatile uint32_t *)(GPIOC_BASE + 0x14UL))

#define GPIOCEN		(1U <<2)

#define PIN13		13U

void delay(volatile uint32_t count){
	while(count--){
		__asm__("nop");
	}
}

int main(void){

	RCC_AHB1ENR |= GPIOCEN;

	GPIOC_MODER  &= ~(0x3U << PIN13 * 2);
	GPIOC_MODER  |= (0x1U << PIN13 * 2);
	while(1){
		GPIOC_ODR ^= (1U << PIN13);
		delay(1000000);
	}
	return 0;
}
