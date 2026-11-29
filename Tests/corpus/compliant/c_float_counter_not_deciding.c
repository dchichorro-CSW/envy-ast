/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_float_counter_not_deciding.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant (Rule 14.1): a floating object the loop changes but does not test is not a
   loop counter. Until 2026-10-16 the first loop was reported, because its third clause
   changed a floating object; that object decides nothing. The third clause is still Rule
   14.2's business, which is a different finding. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

static float32_t accumulate(uint32_t limit, volatile const uint32_t *flag);
static float32_t accumulate(uint32_t limit, volatile const uint32_t *flag)
{
    float32_t g = 0.0F;
    uint32_t  i;

    for (i = 0U; i < limit; i++, g += 0.1F)  //@ R028 R045 R118
    {
    }

    while (*flag != 0U)
    {
        g = g + 1.0F;
    }

    return g;
}
