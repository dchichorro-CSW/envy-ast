/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_goto_out_of_switch.c
* Description: Compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 compliant (Rule 15.3): a goto from a clause to a label after the switch lands in a
   block that encloses the goto. */
#include <stdint.h>

static uint32_t route(uint32_t x);
static uint32_t route(uint32_t x)
{
    uint32_t r = 0U;

    switch (x)
    {
        case 0U:
            goto finish;                   //@ R002
        default:
            r = 1U;
            break;
    }
    r = r + 1U;
finish:
    return r;
}
