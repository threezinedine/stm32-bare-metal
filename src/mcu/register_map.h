#ifndef _REGISTER_MAP_H_
#define _REGISTER_MAP_H_

#define RCC_CR_OFFSET	   (0x00)
#define RCC_CFGR_OFFSET	   (0x04)
#define RCC_APB2ENR_OFFSET (0x18)
#define RCC_APB1ENR_OFFSET (0x1C)

#define GPIOx_CRL_OFFSET (0x00)
#define GPIOx_CRH_OFFSET (0x04)
#define GPIOx_IDR_OFFSET (0x08)
#define GPIOx_ODR_OFFSET (0x0C)

#define TIMx_CR1_OFFSET	  (0x00)
#define TIMx_CR2_OFFSET	  (0x04)
#define TIMx_SMCR_OFFSET  (0x08)
#define TIMx_SR_OFFSET	  (0x10)
#define TIMx_CCMR1_OFFSET (0x18)
#define TIMx_CCMR2_OFFSET (0x1C)
#define TIMx_CCER_OFFSET  (0x20)
#define TIMx_CNT_OFFSET	  (0x24)
#define TIMx_PSC_OFFSET	  (0x28)
#define TIMx_ARR_OFFSET	  (0x2C)
#define TIMx_CCR1_OFFSET  (0x34)
#define TIMx_CCR2_OFFSET  (0x38)
#define TIMx_CCR3_OFFSET  (0x3C)
#define TIMx_CCR4_OFFSET  (0x40)

#endif // _REGISTER_MAP_H_