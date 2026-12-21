#include "tim2.h"
#include "common.h"
#include "gpio/pa1.h"
#include "mcu/mcu.h"

#define TIM2_CR1   ((volatile uint32_t*)(TIM2_ADDR + TIMx_CR1_OFFSET))
#define TIM2_CR2   ((volatile uint32_t*)(TIM2_ADDR + TIMx_CR2_OFFSET))
#define TIM2_SMCR  ((volatile uint32_t*)(TIM2_ADDR + TIMx_SMCR_OFFSET))
#define TIM2_PSC   ((volatile uint32_t*)(TIM2_ADDR + TIMx_PSC_OFFSET))
#define TIM2_ARR   ((volatile uint32_t*)(TIM2_ADDR + TIMx_ARR_OFFSET))
#define TIM2_CCMR1 ((volatile uint32_t*)(TIM2_ADDR + TIMx_CCMR1_OFFSET))
#define TIM2_CCER  ((volatile uint32_t*)(TIM2_ADDR + TIMx_CCER_OFFSET))
#define TIM2_CCR2  ((volatile uint32_t*)(TIM2_ADDR + TIMx_CCR2_OFFSET))

void tim2_setup()
{
	pa1_setup(); // pa1 be used as output of the TIM2 channel 2

	/**
	 * SMS (2:0): 000 (Slave mode disabled)
	 */
	*TIM2_SMCR = *TIM2_SMCR RANGE_CLEAR(2, 0);

	/**
	 * PSC (15:0): 8000 - 1
	 */
	*TIM2_PSC = *TIM2_PSC RANGE_SET_DEC(15, 0, 7999);

	/**
	 * ARR (15:0): 999
	 */
	*TIM2_ARR = *TIM2_ARR RANGE_SET_DEC(15, 0, 999);

	/**
	 * CCR2 (15:0): 500
	 */
	*TIM2_CCR2 = *TIM2_CCR2 RANGE_SET_DEC(15, 0, 500);

	/**
	 * CC2S  (9:8)  : 00  (CC2 as output)
	 * OC2PE (11)   : 1   (preload)
	 * OC2M  (14:12): 110 (PWM Mode 1)
	 */
	*TIM2_CCMR1 = *TIM2_CCMR1 RANGE_SET_VAL(9, 8, 00) BIT_SET(11) RANGE_SET_VAL(14, 12, 110);

	/**
	 * CC2E (4): 1 (On)
	 */
	*TIM2_CCER = *TIM2_CCER BIT_SET(4);

	/**
	 * CEN (0): 1 (Enable)
	 */
	*TIM2_CR1 = *TIM2_CR1 BIT_SET(0);
}