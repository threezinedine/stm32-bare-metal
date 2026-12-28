#include "nvic.h"
#include "common.h"
#include "mcu/mcu.h"

void enable_interrupt(enum isr_handler_type handle_type)
{
	volatile uint32_t*			  irq_register = (volatile uint32_t*)(IRQ_BASE_ADDR + ((handle_type - 16) / 32) * 4);
	*irq_register							   = *irq_register BIT_SET((handle_type - 16) % 32);
}

void disable_interrupt(enum isr_handler_type handle_type)
{
	volatile uint32_t*			  irq_register = (volatile uint32_t*)(IRQ_BASE_ADDR + (handle_type / 32) * 4);
	*irq_register							   = *irq_register BIT_CLEAR(handle_type % 32);
}