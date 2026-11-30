#ifndef _SYS_TIMER_H_
#define _SYS_TIMER_H_

#include "common.h"

enum ClockSource
{
	CLKSRC_EXTERNAL,
	CLKSRC_CORE,
};

void systimer_setup(enum ClockSource clksrc, bool enable_interrupt, uint32_t reload_value);
void systimer_enable();
void systimer_disable();

#endif // _SYS_TIMER_H_