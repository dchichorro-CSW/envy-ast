/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_interval_or.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant (Rule 14.3): comparisons of one object with constants that every value
   it can hold satisfies one of, so the condition is always true -- including the first
   operand of ?:, which is a controlling expression too. */
#include <stdint.h>

static uint32_t classify(int8_t s8a, int32_t x, uint16_t u16a);
static uint32_t classify(int8_t s8a, int32_t x, uint16_t u16a)
{
    uint32_t r = 0U;

    if ((s8a < 10) || (s8a > 5))       //@ R029
    {
        r = 1U;
    }

    if ((x != 1) || (x != 2))          //@ R029
    {
        r = 2U;
    }

    r = ((u16a < 10U) || (u16a >= 10U)) ? 3U : r;   //@ R029 R051

    return r;
}
