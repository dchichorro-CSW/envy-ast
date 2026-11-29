/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_constant_in_range.c
* Description: Compliant case for MISRA C:2025 Rule 12.4 (R115).
********************************************************************************
*/

/* R115 compliant: constant expressions whose value fits the unsigned type they are
   computed in, and arithmetic the rule does not reach.

   A signed constant expression is outside the rule — signed overflow is undefined
   rather than wrapping, and Rule 12.4 is about the modular reduction unsigned types
   perform. A non-constant expression is outside it too: what a variable holds is
   not known here, so the wrap-around cannot be decided. */
#include <limits.h>

static unsigned settle(unsigned value);     //@ R207 R207
static unsigned settle(unsigned value)      //@ R207 R207
{
    unsigned total = 0U;                    //@ R207

    total += UINT_MAX;
    total += UINT_MAX - 1U;
    total += 65535U * 65535U;
    total += 0x40000000U << 1U;

    /* Not constant: the wrap-around, if any, happens at run time. */
    total += value + 1U;
    total += value * 4U;

    return total;
}
