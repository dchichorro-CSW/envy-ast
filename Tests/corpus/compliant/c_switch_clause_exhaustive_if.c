/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_clause_exhaustive_if.c
* Description: Compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 compliant (Rule 16.1): a clause whose last statement is an if/else that leaves on both
   arms is accepted, as Rule 16.3 accepts it in this project -- reading the grammar in full
   would report it, and this reading is kept on purpose. No earlier
   terminator is followed by anything. */
#include <stdint.h>

static uint32_t select_value(uint32_t x, uint32_t c);
static uint32_t select_value(uint32_t x, uint32_t c)
{
    switch (x)
    {
        case 1U:
            if (c != 0U)
            {
                return 1U;
            }
            else
            {
                break;
            }
        default:
            break;
    }

    return 0U;
}
