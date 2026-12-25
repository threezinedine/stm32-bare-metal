#ifndef _COMMON_H_
#define _COMMON_H_

#include <stdbool.h>
#include <stdint.h>

#define BIT_MASK(n)		   (1U << (n))
#define RANGE_MASK(hi, lo) (~(((~0U) << ((hi) + 1)) | ((~0U) >> (32 - (lo)))))

#define BIT_SET(n)		| BIT_MASK(n)
#define BIT_CLEAR(n)	&~BIT_MASK(n)
#define BIT_TOGGLE(n)	^BIT_MASK(n)
#define BIT_GET(reg, n) (((reg) & BIT_MASK(n)) >> (n))

#define RANGE_CLEAR(hi, lo)		   &~RANGE_MASK((hi), (lo))
#define RANGE_SET(hi, low)		   | RANGE_MASK((hi), (lo))
#define RANGE_TOGGLE(hi, low)	   ^RANGE_MASK((hi), (lo))
#define RANGE_SET_VAL(hi, lo, val) RANGE_CLEAR((hi), (lo)) | (0b##val##U << (lo))
#define RANGE_SET_DEC(hi, lo, dec) RANGE_CLEAR((hi), (lo)) | (dec##U << (lo))
#define RANGE_GET(reg, hi, lo)	   (((reg) & RANGE_MASK(hi, lo)) >> (lo))

#endif // _COMMON_H_