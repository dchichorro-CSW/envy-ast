/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_arith.c
* Description: Compliant case for MISRA C:2025 Rule 16.7 (R014).
********************************************************************************
*/

/* R014 compliant: switch on a non-Boolean (masked) integer value.

   The mask is written on unsigned operands, because Rule 10.1 gives a bitwise operator
   only essentially unsigned ones -- its own non-compliant example is `s8a & 2`. What
   this file is about is the controlling expression, and the types it is written in are
   not meant to be the interesting part of it. */
#include <stdint.h>

static uint32_t low_bits(uint32_t x);
static uint32_t low_bits(uint32_t x)
{
    uint32_t r = 0U;
    switch (x & 3U)
    {
        case 0U:  r = 0U; break;
        case 1U:  r = 1U; break;
        default:  r = 9U; break;
    }
    return r;
}
