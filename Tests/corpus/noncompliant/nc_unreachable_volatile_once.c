/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unreachable_volatile_once.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.1 (R051).
********************************************************************************
*/

/* R051 non-compliant (Rule 2.1): code nothing reaches, beside a volatile object or not. A
   constant left operand settles '0 && v' whatever v reads; two tests of an ordinary object
   settle the answer between them however many volatile reads stand beside them; and the
   same tests of a non-volatile local are what Clang's graph is right about. */
#include <stdint.h>

static uint32_t settled(int32_t x);
static uint32_t settled(int32_t x)
{
    volatile int32_t v = 0;
    uint32_t         r = 0U;

    if (0 && (v > 0))                  //@ R029 R096 R120 R051
    {
        r = 1U;                        //@ R051
    }
    if ((v < 10) && ((x > 20) && (x < 5)))
    {
        r = 2U;                        //@ R051
    }
    if ((x < 10) && (x > 20))          //@ R029
    {
        r = 3U;                        //@ R051
    }

    return r;
}
