/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_first_clause_reset.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: a first clause that hands the loop counter's address to a
   function, which may be what sets it -- the clause is taken to set the counter, the
   reading that can only lose a finding; and a counter defined in a declaration of one
   object, and stepped by a compound assignment. */
#include <stdint.h>

static void reset(uint32_t *counter);
static void reset(uint32_t *counter)
{
    *counter = 0U;
}

static uint32_t reset_and_count(const uint32_t *a, uint32_t len);
static uint32_t reset_and_count(const uint32_t *a, uint32_t len)
{
    uint32_t i;
    uint32_t total = 0U;

    for (reset(&i); i < len; i++)
    {
        total += a[ i ];
    }

    for (uint32_t k = 0U; k < len; k += 2U)
    {
        total += a[ k ];
    }

    return total;
}
