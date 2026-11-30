/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_all_clauses_empty.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant (Rule 14.2): all three clauses empty is the rule's exception, for an
   infinite loop; and a first clause may be empty on its own. */
#include <stdint.h>

static uint32_t wait_for(volatile const uint32_t *ready, uint32_t start, uint32_t n);
static uint32_t wait_for(volatile const uint32_t *ready, uint32_t start, uint32_t n)
{
    uint32_t i = start;

    for (;;)
    {
        if (*ready != 0U)
        {
            break;
        }
    }

    for (; i < n; i++)
    {
    }

    return i;
}
