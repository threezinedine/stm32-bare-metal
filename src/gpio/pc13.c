#include "pc13.h"
#include "common.h"
#include "mcu/mcu.h"

#define GPIOC_CRH ((volatile uint32_t*)(GPIO_PORT_C_ADDR + GPIOx_CRH_OFFSET))
#define GPIOC_ODR ((volatile uint32_t*)(GPIO_PORT_C_ADDR + GPIOx_ODR_OFFSET))

void pc13_setup()
{
	/**
	 * CNF13  (23, 22): 00
	 * MODE13 (21, 10): 01
	 */
	*GPIOC_CRH = *GPIOC_CRH RANGE_SET_VAL(23, 22, 00) RANGE_SET_VAL(21, 20, 10);
}

/**
 * ODR13: 13
 */

void pc13_on()
{
	*GPIOC_ODR = *GPIOC_ODR BIT_SET(13);
}

void pc13_off()
{
	*GPIOC_ODR = *GPIOC_ODR BIT_CLEAR(13);
}

void pc13_toggle()
{
	*GPIOC_ODR = *GPIOC_ODR BIT_TOGGLE(13);
}