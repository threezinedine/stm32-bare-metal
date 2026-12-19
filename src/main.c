#include "common.h"
#include "gpio/pc13.h"
#include "rcc/rcc.h"

void k_main(void)
{
	rcc_setup();
	pc13_setup();

	while (1)
	{
		pc13_toggle();

		for (uint32_t i = 0; i < 100000; ++i);
	}
}
