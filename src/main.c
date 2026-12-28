#include "adc/adc.h"
#include "clk_system/clk_system.h"
#include "common.h"
#include "gpio/gpio.h"
#include "nvic/nvic.h"
#include "rcc/rcc.h"
#include "timers/timers.h"

static bool		toggle_led	  = true;
static uint32_t toggle_counts = 0;
static float	voltage		  = 0.0f;

void k_main(void)
{
	rcc_setup();
	pa_setup();
	pc_setup();
	clk_setup();
	system_timer_setup();
	tim2_setup();
	adc1_setup();
	enable_interrupt(ISR_HANDLER_TYPE_ADC1_2);

	while (1)
	{
	}
}

void SysTick_Handler(void)
{
	if (toggle_led)
	{
		pc13_toggle();
	}

	toggle_counts++;

	if (toggle_counts == 5)
	{
		adc1_start();
	}
}

void ADC1_2_Handler(void)
{
	toggle_led = false;
	voltage	   = 3.3f * (float)adc1_get_value() / (float)RANGE_MASK(11, 0);
}