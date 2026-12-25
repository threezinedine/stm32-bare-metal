#include "pa.h"
#include "common.h"
#include "mcu/mcu.h"

#define GPIOA_CRL ((volatile uint32_t*)(GPIO_PORT_A_ADDR + GPIOx_CRL_OFFSET))

void pa_setup()
{
	/**
	 * CNF1  (7:6): 10 (Alternative output push-pull)
	 * MODE1 (5:4): 10 (Output mode max 2MHz)
	 *
	 * CNF3  (15:14): 01 (Floating input)
	 * MODE3 (13:12): 00 (Input mode)
	 */
	*GPIOA_CRL =
		*GPIOA_CRL RANGE_SET_VAL(7, 6, 10) RANGE_SET_VAL(5, 4, 10) RANGE_SET_VAL(15, 14, 01) RANGE_CLEAR(13, 12);
}