#include "rcc.h"
#include "common.h"
#include "mcu/mcu.h"

#define RCC_APB2ENR ((volatile uint32_t*)(RCC_ADDR + RCC_APB2ENR_OFFSET))

void rcc_setup()
{
	/**
	 * IPOCEN (4): SET
	 */
	*RCC_APB2ENR = *RCC_APB2ENR BIT_SET(4);
}