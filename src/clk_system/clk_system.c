#include "clk_system.h"
#include "common.h"
#include "mcu/mcu.h"

#define RCC_CFGR ((volatile uint32_t*)(RCC_ADDR + RCC_CFGR_OFFSET))
#define RCC_CR	 ((volatile uint32_t*)(RCC_ADDR + RCC_CR_OFFSET))

void clk_setup()
{
	/**
	 * HSE    (16): 1 (ON)
	 * HSERDY (17): Status
	 */
	*RCC_CR = *RCC_CR BIT_SET(16);

	while (!BIT_GET(*RCC_CR, 17));

	/**
	 * SW      (1, 0): 01   (HSE)
	 * SWS     (3, 2)
	 * AHB_PSC (7: 4): 0xxx (/1)
	 */
	*RCC_CFGR = *RCC_CFGR RANGE_SET_VAL(1, 0, 01) RANGE_SET_VAL(7, 4, 0000);

	while (RANGE_GET(*RCC_CFGR, 3, 2) != 0b01);
}