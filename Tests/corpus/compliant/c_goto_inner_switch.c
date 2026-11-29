/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_goto_inner_switch.c
* Description: Compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 compliant (Rule 15.3): a goto inside an inner switch that lands in the outer clause
   holding that switch stays in the block it is in. */
#include <stdint.h>

static uint32_t route(uint32_t x, uint32_t y);
static uint32_t route(uint32_t x, uint32_t y)
{
    uint32_t r = 0U;

    switch (x)
    {
        case 0U:
            switch (y)
            {
                case 1U:
                    goto out;              //@ R002
                default:
                    break;
            }
            r = 5U;
        out:
            break;
        default:
            break;
    }

    return r;
}
