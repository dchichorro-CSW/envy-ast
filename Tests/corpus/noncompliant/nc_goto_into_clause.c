/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_into_clause.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant (Rule 15.3): an unbraced switch-clause is a block in its own right for
   this rule, so a goto may reach a label in it only from inside it. These jump from
   one clause into another -- from inside a braced if, too -- which the rule's own example
   marks non-compliant. */
#include <stdint.h>

static uint32_t route(uint32_t x, uint32_t y);
static uint32_t route(uint32_t x, uint32_t y)
{
    uint32_t r = 0U;

    switch (x)
    {
        case 0U:
            if (x == y)
            {
                goto one;                  //@ R002 R004
            }
            break;
        case 1U:
            r = y;
        one:
            r = r + 1U;
            break;
        default:
            break;
    }

    return r;
}
