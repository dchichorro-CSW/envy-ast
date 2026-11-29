/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_clause_braced_after.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 non-compliant (Rule 16.1): the braced form of a clause is one compound statement
   whose items end in the terminator; and a clause a goto lands in after its terminator falls
   off the end of the switch, which the semantic test of Rule 16.3 does not see. */
#include <stdint.h>

static void use32(uint32_t x);
static void use32(uint32_t x)
{
    (void)x;
}

static void select_value(uint32_t x, uint32_t c);
static void select_value(uint32_t x, uint32_t c)
{
    switch (x)
    {
        case 1U:
        {
            break;
            use32(1U);               //@ R008 R051
        }
        case 2U:
            if (c != 0U)
            {
                goto tail;           //@ R002 R004
            }
            break;
        default:
            break;
        tail:                        //@ R008
            use32(2U);
    }
}
