/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_float_counter_not_monotonic.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant (Rule 14.1): a floating object that does not move the same way on every
   iteration is not a loop counter -- stepped one way and then the other, recomputed from
   itself by something other than a constant step, or stepped by zero. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

static float32_t refine(float32_t x, float32_t limit);
static float32_t refine(float32_t x, float32_t limit)
{
    float32_t f = x;

    while (f < limit)
    {
        f += 0.1F;
        f -= 0.2F;
    }

    while (f > limit)
    {
        f = 10.0F * (f - limit);
    }

    while (f < limit)
    {
        f += 0.0F;
    }

    return f;
}
