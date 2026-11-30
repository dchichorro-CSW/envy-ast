/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_interval_guarded.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 compliant (Rule 14.3): comparisons that look as though they settle the answer but do
   not -- two different objects; a signed object compared in unsigned arithmetic, which is
   true for -1; a floating object, which can be a NaN; a volatile one, which can change
   between the reads; a side effect; and a range that some values satisfy. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

extern volatile int8_t vs8;            //@ R088

static int32_t next_value(void);
static int32_t next_value(void)
{
    return 4;
}

static uint32_t guarded(int8_t low, int8_t high, int32_t x, float64_t d);
static uint32_t guarded(int8_t low, int8_t high, int32_t x, float64_t d)
{
    uint32_t r = 0U;

    if ((low < 3) && (high > 7))
    {
        r = 1U;
    }
    if ((x < 3) && (x > 7U))           //@ R099
    {
        r = 2U;
    }
    if ((d < 1.0) || (d > 0.5))
    {
        r = 3U;
    }
    if ((vs8 < 3) && (vs8 > 7))        //@ R120
    {
        r = 4U;
    }
    if ((x < next_value()) && (x > 7))
    {
        r = 5U;
    }
    if ((x > 0) && (x < 10))
    {
        r = 6U;
    }

    return r;
}
