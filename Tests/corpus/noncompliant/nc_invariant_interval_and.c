/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_interval_and.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant (Rule 14.3): comparisons of one object with constants that no value of
   it can satisfy together, so the condition is always false. Neither the first nor the last
   folds, and neither is one comparison its type settles. */
#include <stdint.h>

static uint32_t classify(int8_t level, int32_t x);
static uint32_t classify(int8_t level, int32_t x)
{
    uint32_t r = 0U;

    if ((level < 3) && (level > 7))    //@ R029
    {
        r = 1U;                        //@ R051
    }

    if ((x == 1) && (x == 2))          //@ R029
    {
        r = 2U;                        //@ R051
    }

    do                                 //@ R029
    {
        r = r + 1U;
    } while ((level < 3) && (level > 7));

    return r;
}
