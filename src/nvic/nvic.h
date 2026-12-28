#ifndef _NVIC_H_
#define _NVIC_H_

#define _CONCAT(a, b) a##b
#define CONCAT(a, b)  _CONCAT(a, b)

enum isr_handler_type
{
	ISR_HANDLER_TYPE_Reset = 1,
#define ARM_INTERRUPT_DEF(interrupt) ISR_HANDLER_TYPE_##interrupt,
#define ARM_INTERRUPT_RESERVED()	 CONCAT(ISR_HANDLER_TYPE_RESERVED_, __LINE__),
#include "arm_interrupts.def"
#undef ARM_INTERRUPT_RESERVED
#undef ARM_INTERRUPT_DEF

#define INTERRUPT_DEF(interrupt) ISR_HANDLER_TYPE_##interrupt,
#include "mcu/interrupts_def.h"
#undef INTERRUPT_DEF

	ISR_HANDLER_TYPE_COUNT,
};

void enable_interrupt(enum isr_handler_type handle_type);
void disable_interrupt(enum isr_handler_type handle_type);

#endif // _NVIC_H_