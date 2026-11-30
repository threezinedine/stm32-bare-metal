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

#define SW(x)	 (x)
#define SW_MASK	 ((1 << 1) | (1 << 0))
#define SWS_MASK ((1 << 3) | (1 << 2))

#define PLLON(x)	((x) << 24)
#define PLLON_MASK	(PLLON(1U))
#define PLLRDY(x)	((x) << 25)
#define PLLRDY_MASK (PLLRDY(1U))

#define PLLXTPRE(x)	  ((x) << 17)
#define PLLXTPRE_MASK (PLLXTPRE(1U))

#define PLLSRC(x)	((x) << 16)
#define PLLSRC_MASK (PLLSRC(16U))

#define PLLMUL(x)	((x) << 18)
#define PLLMUL_MASK (PLLMUL(1U))

#define MCO_MASK   ((1 << 27) | (1 << 26) | (1 << 25) | (1 << 24))
#define MCO_SYSCLK ((0 << 27) | (1 << 26) | (0 << 25) | (0 << 24))

// TODO: remove later
#define GPIOA_CRL_OFFSET  (0x00)
#define GPIOA_CR_REGISTER ((volatile uint64_t*)(GPIOA_BASE_ADDR + GPIOA_CRL_OFFSET))

#define GPIOA8_MODE_MASK  ((1ULL << 33) | (1ULL << 32))
#define GPIOA8_MODE_VALUE ((1ULL << 33) | (1ULL << 32))
#define GPIOA8_CNF_MASK	  ((1ULL << 35) | (1ULL << 34))
#define GPIOA8_CNF_VALUE  ((1ULL << 35) | (0ULL << 34))

#define FLASH_ACR_ADDRESS  (0x40022000)
#define FLASH_ACR_REGISTER ((volatile uint32_t*)(FLASH_ACR_ADDRESS))

#define LATENCY(x)	 ((x))
#define LATENCY_MASK (LATENCY(7U))

void setup_clk(void)
{
	uint32_t mask	 = PLL_ON_MASK | HSE_ON_MASK | HSI_ON_MASK;
	uint32_t value	 = HSE_ON_MASK;
	*RCC_RC_REGISTER = (*RCC_RC_REGISTER & ~mask) | value;
	while (!(*RCC_RC_REGISTER & HSE_RDY_MASK));

	// choose PLLXTPRE original
	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~PLLXTPRE_MASK) | PLLXTPRE(0);

	// choose hse
	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~PLLSRC_MASK) | PLLSRC(1);

	// choose multiplication
	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~PLLMUL_MASK) | PLLMUL(7U);

	*RCC_RC_REGISTER = (*RCC_RC_REGISTER) | PLLON(1);
	while (!(*RCC_RC_REGISTER & PLLRDY_MASK));

	const uint32_t sw_value = SW(2U);
	*RCC_CFGR_REGISTER		= (*RCC_CFGR_REGISTER & ~SW_MASK) | sw_value;
	while ((*RCC_CFGR_REGISTER & SWS_MASK) >> 2 != sw_value);

	// setup flash latency
	*FLASH_ACR_REGISTER = (*FLASH_ACR_REGISTER & ~LATENCY_MASK) | LATENCY(2U);

	// TODO: forward clk to the
	*RCC_CFGR_REGISTER = (*RCC_CFGR_REGISTER & ~MCO_MASK) | MCO_SYSCLK;

	// enable alternative function
	*GPIOA_CR_REGISTER = (*GPIOA_CR_REGISTER & ~GPIOA8_MODE_MASK) | GPIOA8_MODE_VALUE;
	*GPIOA_CR_REGISTER = (*GPIOA_CR_REGISTER & ~GPIOA8_CNF_MASK) | GPIOA8_CNF_VALUE;
}