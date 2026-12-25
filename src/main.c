#include "clk_system/clk_system.h"
#include "common.h"
#include "gpio/gpio.h"
#include "rcc/rcc.h"
#include "timers/timers.h"

void k_main(void)
{
	rcc_setup();
	pa_setup();
	pc_setup();
	clk_setup();
	system_timer_setup();
	tim2_setup();

	while (1)
	{
	}
}

void SysTick_Handler(void)
{
	pc13_toggle();
}