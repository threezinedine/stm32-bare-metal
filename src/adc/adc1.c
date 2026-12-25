#include "common.h"

#include "adc1.h"
#include "mcu/mcu.h"

#define ADC1_SR	  ((volatile uint32_t*)(ADC1_ADDR + ADCx_SR_OFFSET))
#define ADC1_CR1  ((volatile uint32_t*)(ADC1_ADDR + ADCx_CR1_OFFSET))
#define ADC1_CR2  ((volatile uint32_t*)(ADC1_ADDR + ADCx_CR2_OFFSET))
#define ADC1_SQR1 ((volatile uint32_t*)(ADC1_ADDR + ADCx_SQR1_OFFSET))
#define ADC1_SQR2 ((volatile uint32_t*)(ADC1_ADDR + ADCx_SQR2_OFFSET))
#define ADC1_SQR3 ((volatile uint32_t*)(ADC1_ADDR + ADCx_SQR3_OFFSET))
#define ADC1_DR	  ((const volatile uint32_t*)(ADC1_ADDR + ADCx_DR_OFFSET))

void adc1_setup()
{
	/**
	 * L (23:20): 0000 (1 conversion)
	 */
	*ADC1_SQR1 = *ADC1_SQR1 RANGE_CLEAR(23, 20);

	/**
	 * SQ1 (4:0): 3
	 */
	*ADC1_SQR3 = *ADC1_SQR3 RANGE_SET_DEC(4, 0, 3);

	/**
	 * EOCIE (5): SET
	 */
	*ADC1_CR1 = *ADC1_CR1 BIT_SET(5);

	adc1_start(); // start the adc1 first
}

void adc1_start()
{
	/**
	 * ADON (0): SET
	 */
	*ADC1_CR2 = *ADC1_CR2 BIT_SET(0);
}

uint16_t adc1_get_value()
{
	return (uint16_t)(RANGE_GET(*ADC1_DR, 15, 0));
}