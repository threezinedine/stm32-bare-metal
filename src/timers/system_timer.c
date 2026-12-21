#include "system_timer.h"
#include "common.h"
#include "mcu/mcu.h"

#define SYSTICK_CONTROL_STATUS ((volatile uint32_t*)SYSTICK_CONTROL_STATUS_ADDR)
#define SYSTICK_RELOAD_VALUE   ((volatile uint32_t*)SYSTICK_RELOAD_VALUE_ADDR)

void system_timer_setup()
{
	/**
	 * Reload (23, 0): 999
	 */
	*SYSTICK_RELOAD_VALUE = *SYSTICK_RELOAD_VALUE RANGE_SET_DEC(23, 0, 999999);

	/**
	 * CLKSOURCE (2): 0 (/8 clk)
	 * TICKINT   (1): 1 (pends SysTick handler)
	 * ENABLE    (0): 1 (enable)
	 */
	*SYSTICK_CONTROL_STATUS = *SYSTICK_CONTROL_STATUS BIT_CLEAR(2) BIT_SET(1) BIT_SET(0);
}