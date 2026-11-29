/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_constant_wraparound.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.4 (R115).
********************************************************************************
*/

/* R115 non-compliant: constant expressions that wrap around in an unsigned type.
   Unsigned arithmetic never overflows — it reduces silently modulo the type's
   range, which may be deliberate at run time but almost never is for a value the
   compiler works out, where it usually means an arithmetic mistake or a constant
   that no longer fits the type it was written for. */
#include <limits.h>

static unsigned settle(void);               //@ R207
static unsigned settle(void)                //@ R207
{
    unsigned total = 0U;                    //@ R207

    total += 0U - 1U;              //@ R115
    total += UINT_MAX + 1U;        //@ R115
    total += 65536U * 65536U;      //@ R115
    total += 3U - 5U;              //@ R115

    return total;
}
