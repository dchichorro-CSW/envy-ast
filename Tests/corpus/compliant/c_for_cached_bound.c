/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_cached_bound.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: the bound cached in the first clause BESIDE the counter.
   The first clause sets the loop counter, and caching the bound there as well is not
   asked about: the user decided on 2026-10-17 that a first clause is the counter's when
   any of its assignments sets the counter. The same loop with the counter set on the
   line above is nc_for_cached_bound.c. The first loop's comma is Rule 12.3's (R045),
   which advises against the operator; the second loop is the form that needs none. */

#include "c_for_cached_bound.h"

static uint32_t count_positive(const int32_t *a);
static uint32_t count_positive(const int32_t *a)
{
    uint32_t i;
    uint32_t n;
    uint32_t total = 0U;

    for (i = 0U, n = row_count(); i < n; i++)    //@ R045
    {
        if (a[ i ] > 0)
        {
            total += 1U;
        }
    }

    return total;
}

static uint32_t count_declared(const int32_t *a);
static uint32_t count_declared(const int32_t *a)
{
    uint32_t total = 0U;

    for (uint32_t i = 0U, n = row_count(); i < n; i++)
    {
        if (a[ i ] < 0)
        {
            total += 1U;
        }
    }

    return total;
}
