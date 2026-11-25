#include "clk_setup.h"
#include "common.h"

#define RCC_CR_OFFSET	0x00
#define RCC_RC_REGISTER ((volatile uint32_t*)(RCC_BASE_ADDR + RCC_CR_OFFSET))

#define PLL_ON_MASK	 (1U << 24)
#define HSE_ON_MASK	 (1U << 16)
#define HSI_ON_MASK	 (1U << 0)
#define HSE_RDY_MASK (1U << 17)

#define RCC_CFGR_OFFSET	  0x04
#define RCC_CFGR_REGISTER ((volatile uint32_t*)(RCC_BASE_ADDR + RCC_CFGR_OFFSET))

#define SW_MASK	 ((1 << 1) | (1 << 0))
#define SWS_MASK ((1 << 3) | (1 << 2))

#define MCO_MASK   ((1 << 27) | (1 << 26) | (1 << 25) | (1 << 24))
#define MCO_SYSCLK ((0 << 27) | (1 << 26) | (0 << 25) | (0 << 24))

// TODO: remove later
#define GPIOA_CRL_OFFSET  (0x00)
#define GPIOA_CR_REGISTER ((volatile uint64_t*)(GPIOA_BASE_ADDR + GPIOA_CRL_OFFSET))

#define GPIOA8_MODE_MASK  ((1ULL << 33) | (1ULL << 32))
#define GPIOA8_MODE_VALUE ((1ULL << 33) | (1ULL << 32))
#define GPIOA8_CNF_MASK	  ((1ULL << 35) | (1ULL << 34))
#define GPIOA8_CNF_VALUE  ((1ULL << 35) | (0ULL << 34))

void setup_clk(void)
{
	uint32_t mask	 = PLL_ON_MASK | HSE_ON_MASK | HSI_ON_MASK;
	uint32_t value	 = HSE_ON_MASK;
	*RCC_RC_REGISTER = (*RCC_RC_REGISTER & ~mask) | value;
	while (!(*RCC_RC_REGISTER & HSE_RDY_MASK));

	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~SW_MASK) | 0b01;

	while ((*RCC_CFGR_REGISTER & SWS_MASK) >> 2 != 0b01);

	// TODO: forward clk to the
	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~MCO_MASK) | MCO_SYSCLK;

	// enable alternative function
	*GPIOA_CR_REGISTER = (*GPIOA_CR_REGISTER & ~GPIOA8_MODE_MASK) | GPIOA8_MODE_VALUE;
	*GPIOA_CR_REGISTER = (*GPIOA_CR_REGISTER & ~GPIOA8_CNF_MASK) | GPIOA8_CNF_VALUE;
}