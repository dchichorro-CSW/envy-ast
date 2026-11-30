/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_first_clause_holder.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: a first clause that sets or defines the object the loop
   counter is part of sets the counter with it -- a structure defined with an
   initializer, the same with designators, a structure assigned whole, and an array
   defined with one. The first cut of the first-clause facet compared the clause
   against the counter's own spelling and reported all four. */
#include <stdint.h>

struct cursor
{
    uint32_t pos;
    uint32_t len;
};

static struct cursor cursor_over(uint32_t len);
static struct cursor cursor_over(uint32_t len)
{
    struct cursor c = { 0U, len };

    return c;
}

static uint32_t walk_defined(const uint32_t *a, uint32_t len);
static uint32_t walk_defined(const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (struct cursor c = cursor_over(len); c.pos < c.len; c.pos++)
    {
        total += a[ c.pos ];
    }

    return total;
}

static uint32_t walk_designated(const uint32_t *a, uint32_t len);
static uint32_t walk_designated(const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (struct cursor c = { .pos = 0U, .len = len }; c.pos < c.len; c.pos++)
    {
        total += a[ c.pos ];
    }

    return total;
}

static uint32_t walk_assigned(const uint32_t *a, uint32_t len);
static uint32_t walk_assigned(const uint32_t *a, uint32_t len)
{
    struct cursor c;
    uint32_t      total = 0U;

    for (c = cursor_over(len); c.pos < c.len; c.pos++)
    {
        total += a[ c.pos ];
    }

    return total;
}

static uint32_t walk_array(const uint32_t *a, uint32_t len);
static uint32_t walk_array(const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (uint32_t at[ 1 ] = { 0U }; at[ 0 ] < len; at[ 0 ]++)
    {
        total += a[ at[ 0 ] ];
    }

    return total;
}
