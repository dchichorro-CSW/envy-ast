/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_goto_same_clause.c
* Description: Compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 compliant (Rule 15.3): the label and the goto are in the same switch-clause, so the
   label is in the block the goto is in -- also when the goto is inside a block within that
   clause. */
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
                goto done;                 //@ R002
            }
            r = 2U;
        done:
            break;
        default:
            break;
    }

    return r;
}
