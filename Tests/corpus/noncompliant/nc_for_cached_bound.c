/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_cached_bound.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: the first clause caches the loop bound and leaves the
   counter to the line above. An early version passed this shape over as an idiom; the
   first clause came back on 2026-10-17, with this shape -- a first clause that sets
   something other than the counter -- among those it reports. c_for_cached_bound.c is
   the compliant way to cache the bound. */
#include <stdint.h>

#include "nc_for_cached_bound.h"

static uint32_t count_positive(const int32_t *a);
static uint32_t count_positive(const int32_t *a)
{
    uint32_t i     = 0U;
    uint32_t n;
    uint32_t total = 0U;

    for (n = row_count(); i < n; i++)        //@ R028
    {
        if (a[ i ] > 0)
        {
            total += 1U;
        }
    }

    return total;
}

static uint32_t sum_to_end(const uint32_t *a, uint32_t start);
static uint32_t sum_to_end(const uint32_t *a, uint32_t start)
{
    uint32_t first = start;
    uint32_t end;
    uint32_t total = 0U;

    for (end = row_count() - 1U; first <= end; first++)    //@ R028
    {
        total += a[ first ];
    }

    return total;
}

static uint32_t count_down(const uint32_t *a, uint32_t count);
static uint32_t count_down(const uint32_t *a, uint32_t count)
{
    uint32_t remaining = count;
    uint32_t limit;
    uint32_t total = 0U;

    for (limit = 4U; remaining > 0U; remaining--)          //@ R028
    {
        total += (a[ remaining ] < limit) ? 1U : 0U;
    }

    return total;
}
