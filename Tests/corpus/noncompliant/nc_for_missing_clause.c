/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_missing_clause.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant (Rule 14.2): every clause may be empty together, for an infinite loop,
   and the first may be empty on its own; a second or a third clause left out is not one of
   those forms. */
#include <stdint.h>

static uint32_t find(const uint32_t *values, uint32_t n, uint32_t key);
static uint32_t find(const uint32_t *values, uint32_t n, uint32_t key)
{
    uint32_t i;
    uint32_t hits = 0U;

    for (i = 0U; i < n; )              //@ R028
    {
        i = i + 1U;
    }

    for (i = 0U; ; i++)                //@ R028
    {
        if (values[ i ] == key)
        {
            break;
        }
    }

    for (i = 0U; ; )                   //@ R028
    {
        if (hits > n)
        {
            break;
        }
        hits = hits + 1U;
    }

    return i;
}
