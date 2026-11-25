#include "clk_setup.h"
#include "pc13.h"
#include <stdint.h>

void k_main(void)
{
	setup_pc13();
	setup_clk();

	while (1)
	{
		for (uint32_t i = 0; i < 60000; ++i)
		{
		}
		pc13_toggle();
	}
}