/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_while.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant (Rule 14.1): a while loop and a do loop have counters as surely as a
   for loop does -- an object that moves the same way on every iteration and decides when the
   loop ends. Rule 14.1's own non-compliant example is the first of these. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

static uint32_t steps(void);
static uint32_t steps(void)
{
    float32_t f = 0.0F;
    float64_t d = 10.0;
    uint32_t  n = 0U;

    while (f < 1.0F)                 //@ R027
    {
        f += 0.001F;
        n = n + 1U;
    }

    do                               //@ R027
    {
        d -= 0.5;
        n = n + 1U;
    } while (d > 0.0);

    return n;
}
