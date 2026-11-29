/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_first_clause_aliases.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: a first clause that stores through a pointer into the
   loop counter written another way -- '*a' for 'a[ 0 ]', 'c->pos' for '( *c ).pos' --
   or into a counter of static storage through a pointer of its type. The identity of
   two lvalues is read from how they are written and never invents aliasing, so a store
   it cannot match is taken to set a counter it may reach. */
#include <stdint.h>

struct cursor
{
    uint32_t pos;
    uint32_t len;
};

static uint32_t first_element(uint32_t *a, uint32_t len);
static uint32_t first_element(uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (*a = 0U; a[ 0 ] < len; a[ 0 ]++)
    {
        total += a[ 1 ];
    }

    return total;
}

static uint32_t member_two_ways(struct cursor *c, const uint32_t *a);
static uint32_t member_two_ways(struct cursor *c, const uint32_t *a)
{
    uint32_t total = 0U;

    for (c->pos = 0U; (*c).pos < c->len; (*c).pos++)
    {
        total += a[ c->pos ];
    }

    return total;
}

static uint32_t        s_cursor    = 0U;
static uint32_t *const s_cursor_at = &s_cursor;

static uint32_t through_alias(const uint32_t *a, uint32_t len);
static uint32_t through_alias(const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (*s_cursor_at = 0U; s_cursor < len; s_cursor++)
    {
        total += a[ s_cursor ];
    }

    return total;
}
