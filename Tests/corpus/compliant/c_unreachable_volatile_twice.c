/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unreachable_volatile_twice.c
* Description: Compliant case for MISRA C:2025 Rule 2.1 (R051).
********************************************************************************
*/

/* R051 compliant (Rule 2.1): code behind a condition that reads a volatile object twice.
   Clang's graph calls '( v < 10) && ( v > 20 )' false by comparing the two tests, which
   holds for any one value; a volatile object may return a different value at each read, so
   the code it guards can run. All three bodies were reported as unreachable until
   2026-10-17. A volatile object declared at file scope never was, Clang treating it as a
   configuration value. */
#include <stdint.h>

static uint32_t sampled(void);
static uint32_t sampled(void)
{
    volatile int32_t v = 0;
    uint32_t         r = 0U;

    if ((v < 10) && (v > 20))          //@ R120
    {
        r = 1U;
    }
    while ((v > 20) && (v < 10))       //@ R120
    {
        r = 2U;
    }
    if ((v < 10) || (v > 5))           //@ R120
    {
        r = r + 1U;
    }
    else
    {
        r = 3U;
    }

    return r;
}
