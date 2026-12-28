#include "mcu/config.h"
#include <stdint.h>

#define SRAM_START_ADDR				   (0x20000000)
#define STACK_TOP					   (SRAM_START_ADDR + SRAM_SIZE - 4) // Stack top address
#define CORTEX_DEFAULT_ISR_VECTOR_SIZE (16)

static void Reset_Handler(void);
static void Default_Handler(void);

#define ARM_INTERRUPT_DEF(interrupt) void interrupt##_Handler(void) __attribute__((weak, alias("Default_Handler")));
#define ARM_INTERRUPT_RESERVED()
#include "arm_interrupts.def"
#undef ARM_INTERRUPT_RESERVED
#undef ARM_INTERRUPT_DEF

#define INTERRUPT_DEF(interrupt) void interrupt##_Handler(void) __attribute__((weak, alias("Default_Handler")));
#include "mcu/interrupts_def.h"
#undef INTERRUPT_DEF

uint32_t isr_vector[CORTEX_DEFAULT_ISR_VECTOR_SIZE + ISR_VECTOR_SIZE] __attribute__((section(".isr_vector"))) = {
	STACK_TOP,
	(uint32_t)Reset_Handler,
#define ARM_INTERRUPT_DEF(interrupt) (uint32_t)interrupt##_Handler,
#define ARM_INTERRUPT_RESERVED()	 0,
#include "arm_interrupts.def"
#undef ARM_INTERRUPT_RESERVED
#undef ARM_INTERRUPT_DEF

#define INTERRUPT_DEF(interrupt) (uint32_t)interrupt##_Handler,
#include "mcu/interrupts_def.h"
#undef INTERRUPT_DEF
};

extern void		k_main(void);
extern uint32_t _ro_end;
extern uint32_t _data_start;
extern uint32_t _data_end;
extern uint32_t _bss_start;
extern uint32_t _bss_end;

static void Reset_Handler(void)
{
	uint8_t* flash_data	 = (uint8_t*)&_ro_end;
	uint8_t* ram_data	 = (uint8_t*)SRAM_START_ADDR;
	uint32_t data_length = (uint32_t)&_data_end - (uint32_t)&_data_start;
	uint32_t bss_length	 = (uint32_t)&_bss_end - (uint32_t)&_bss_start;

	for (uint32_t i = 0; i < data_length; ++i)
	{
		ram_data[i] = flash_data[i];
	}

	for (uint32_t i = data_length; i < data_length + bss_length; ++i)
	{
		ram_data[i] = 0x00;
	}

	k_main();
}

static void Default_Handler(void)
{
	while (1)
	{
	}
}