/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_into_default.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant (Rule 15.3): a jump into the default clause, and a jump to a label
   written directly after another clause's case label -- the label is that clause's. */
#include <stdint.h>

static uint32_t route(uint32_t x);
static uint32_t route(uint32_t x)
{
    uint32_t r = 0U;

    switch (x)
    {
        case 1U:
            goto fallback;                 //@ R002 R004
        default:
        fallback:
            r = 9U;
            break;
    }

    switch (x)
    {
        case 0U:
            goto second;                   //@ R002 R004
        case 1U:
        second:
            r = r + 1U;
            break;
        default:
            break;
    }

    return r;
}
