#include "rcc.h"
#include "common.h"
#include "mcu/mcu.h"

#define RCC_CFGR	((volatile uint32_t*)(RCC_ADDR + RCC_CFGR_OFFSET))
#define RCC_APB1ENR ((volatile uint32_t*)(RCC_ADDR + RCC_APB1ENR_OFFSET))
#define RCC_APB2ENR ((volatile uint32_t*)(RCC_ADDR + RCC_APB2ENR_OFFSET))

void rcc_setup()
{
	/**
	 * IPOCEN (4): SET
	 * IPOAEN (2): SET
	 * ADC1   (9): SET
	 */
	*RCC_APB2ENR = *RCC_APB2ENR BIT_SET(4) BIT_SET(2) BIT_SET(9);

	/**
	 * TIM2 (0): SET
	 */
	*RCC_APB1ENR = *RCC_APB1ENR BIT_SET(0);

	/**
	 * PPRE1 (10:8): 000 (not divided)
	 */
	*RCC_CFGR = *RCC_CFGR RANGE_CLEAR(10, 8);
}