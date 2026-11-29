/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_clause_jumps_inside.c
* Description: Compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 compliant (Rule 16.1): the statement list before a clause's terminator may hold
   jumps of its own, so a clause that ends in its terminator is well-formed however many
   terminators come before it. Rule 2.1 reports the unreachable ones; Rule 16.1 does not. */
#include <stdint.h>

static void use32(uint32_t x);
static void use32(uint32_t x)
{
    (void)x;
}

static uint32_t select_value(uint32_t x);
static uint32_t select_value(uint32_t x)
{
    switch (x)
    {
        case 1U:
            use32(1U);
            break;
            use32(2U);               //@ R051
            break;
        case 2U:
            return 2U;
            break;                   //@ R051
        case 3U:
            break;
            break;                   //@ R051
        default:
            break;
    }

    return 0U;
}
