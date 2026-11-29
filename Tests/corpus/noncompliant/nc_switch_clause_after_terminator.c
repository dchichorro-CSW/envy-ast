/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_clause_after_terminator.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 non-compliant (Rule 16.1): a switch-clause is a statement list followed by one
   terminator. These go on after their terminator and end in something else, which the
   grammar does not allow; the code after it is also unreachable, which is Rule 2.1's. */
#include <stdint.h>
#include <stdlib.h>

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
            return 1U;
            use32(2U);               //@ R008 R051
        case 2U:
            abort();                 //@ R155
            use32(3U);               //@ R008 R051
        case 3U:
            use32(4U);
            break;
        default:
            return 0U;
            use32(9U);               //@ R008 R051
    }

    return 0U;
}
