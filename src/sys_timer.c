#include "sys_timer.h"

#define SYSTICK_CONTROL_AND_STATUS_ADDRESS	(0xe000e010)
#define SYSTICK_CONTROL_AND_STATUS_REGISTER ((volatile uint32_t*)(SYSTICK_CONTROL_AND_STATUS_ADDRESS))

#define SYSTICK_RELOAD_VALUE_ADDRESS  (0xe000e014)
#define SYSTICK_RELOAD_VALUE_REGISTER ((volatile uint32_t*)(SYSTICK_RELOAD_VALUE_ADDRESS))

#define SYSTICK_CURRENT_VALUE_ADDRESS  (0xe000e014)
#define SYSTICK_CURRENT_VALUE_REGISTER ((volatile uint32_t*)(SYSTICK_CURRENT_VALUE_ADDRESS))

#define CLK_SRC(x) ((x) << 2)
#define TICKINT(x) ((x) << 1)
#define ENABLE(x)  (x)

void systimer_setup(enum ClockSource clksrc, bool enable_interrupt, uint32_t reload_value)
{
	*SYSTICK_CONTROL_AND_STATUS_REGISTER |=
		CLK_SRC(clksrc == CLKSRC_EXTERNAL ? 0U : 1U) | TICKINT(enable_interrupt ? 1U : 0U);
	*SYSTICK_RELOAD_VALUE_REGISTER = reload_value;
}

void systimer_enable()
{
	*SYSTICK_CONTROL_AND_STATUS_REGISTER |= ENABLE(1U);
}

void systimer_disable()
{
	*SYSTICK_CONTROL_AND_STATUS_REGISTER |= ENABLE(0U);
}