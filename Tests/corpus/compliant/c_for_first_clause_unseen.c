/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_first_clause_unseen.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: a first clause whose call may be what sets the loop
   counter is taken to set it, the reading that can only lose a finding -- a call handed
   the address of the structure that holds the counter, one handed the pointer the
   counter is reached through, one that may set a counter of static storage, and one
   handed a local array whose element is the counter. */
#include <stdint.h>

struct cursor
{
    uint32_t pos;
    uint32_t len;
};

static void cursor_start(struct cursor *c, uint32_t len);
static void cursor_start(struct cursor *c, uint32_t len)
{
    c->pos = 0U;
    c->len = len;
}

static uint32_t from_address(const uint32_t *a, uint32_t len);
static uint32_t from_address(const uint32_t *a, uint32_t len)
{
    struct cursor c;
    uint32_t      total = 0U;

    for (cursor_start(&c, len); c.pos < c.len; c.pos++)
    {
        total += a[ c.pos ];
    }

    return total;
}

static uint32_t through_pointer(struct cursor *c, const uint32_t *a, uint32_t len);
static uint32_t through_pointer(struct cursor *c, const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (cursor_start(c, len); c->pos < c->len; c->pos++)
    {
        total += a[ c->pos ];
    }

    return total;
}

static uint32_t s_position = 0U;

static void rewind_position(void);
static void rewind_position(void)
{
    s_position = 0U;
}

static uint32_t of_static_storage(const uint32_t *a, uint32_t len);
static uint32_t of_static_storage(const uint32_t *a, uint32_t len)
{
    uint32_t total = 0U;

    for (rewind_position(); s_position < len; s_position++)
    {
        total += a[ s_position ];
    }

    return total;
}

static void clear_first(uint32_t *pair);
static void clear_first(uint32_t *pair)
{
    pair[ 0 ] = 0U;
}

static uint32_t of_local_array(const uint32_t *a, uint32_t len);
static uint32_t of_local_array(const uint32_t *a, uint32_t len)
{
    uint32_t pair[ 2 ] = { 0U, 0U };
    uint32_t total     = 0U;

    for (clear_first(pair); pair[ 0 ] < len; pair[ 0 ]++)
    {
        total += a[ pair[ 0 ] ] + pair[ 1 ];
    }

    return total;
}
