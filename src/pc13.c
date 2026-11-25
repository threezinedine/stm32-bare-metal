#include "pc13.h"
#include "common.h"
#include <stdint.h>

#define RCC_APB2ENR_OFFSET (0x18)
#define RCC_APB2ENR_ADDR   (*(volatile uint32_t*)(RCC_BASE_ADDR + RCC_APB2ENR_OFFSET))

#define IOPCEN (1U << 4)
#define IOPAEN (1U << 2)

#define GPIOC_CR   (*(volatile uint64_t*)(GPIOC_BASE_ADDR))
#define GPIOC_IDR  (*(volatile uint32_t*)(GPIOC_BASE_ADDR + 0x8))
#define GPIOC_ODR  (*(volatile uint32_t*)(GPIOC_BASE_ADDR + 0xc))
#define GPIOC_BSRR (*(volatile uint32_t*)(GPIOC_BASE_ADDR + 0x10))
#define GPIOC_BRR  (*(volatile uint32_t*)(GPIOC_BASE_ADDR + 0x14))
#define GPIOC_LCKR (*(volatile uint32_t*)(GPIOC_BASE_ADDR + 0x18))

void setup_pc13(void)
{
	RCC_APB2ENR_ADDR |= IOPCEN | IOPAEN;

	GPIOC_CR &= ~(0xFULL << 52);
	GPIOC_CR |= (0b0001ULL << 52);
}

void pc13_enable()
{
	GPIOC_ODR &= ~(1U << 13);
}

void pc13_disable()
{
	GPIOC_ODR |= (1U << 13);
}

void pc13_toggle()
{
	GPIOC_ODR ^= (1U << 13);
}