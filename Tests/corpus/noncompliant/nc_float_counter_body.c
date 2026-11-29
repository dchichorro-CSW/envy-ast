/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_body.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant (Rule 14.1): the floating counter is stepped in the body rather than
   in the third clause, or scaled by a constant factor -- a value multiplied by a positive
   constant other than one moves the same way on every iteration for as long as it is not
   zero. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

static uint32_t walk(void);
static uint32_t walk(void)
{
    float32_t f = 0.0F;
    float64_t d = 1.0;
    uint32_t  i;
    uint32_t  n = 0U;

    for (i = 0U; f < 3.0F; i++)      //@ R027 R028
    {
        f += 0.5F;
    }

    while (d < 100.0)                //@ R027
    {
        d = d * 2.0;
        n = n + i;
    }

    return n;
}
