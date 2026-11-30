#include "clk_setup.h"
#include "pc13.h"
#include "sys_timer.h"
#include <stdint.h>

uint32_t g_systick = 0;

void k_main(void)
{
	setup_pc13();
	setup_clk();
	systimer_setup(CLKSRC_CORE, true, 16000000);
	systimer_enable();

	while (1)
	{
	}
}

void SysTick_Handler(void)
{
	g_systick++;
	pc13_toggle();
}