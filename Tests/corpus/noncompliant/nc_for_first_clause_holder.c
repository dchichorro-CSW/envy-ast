/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_first_clause_holder.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: a first clause that sets or defines an object, and not
   the one the loop counter is part of -- another structure of the same type, a copy of
   the counter's structure handed to a function, a pointer to the structure the counter
   is reached through by another pointer -- and a declaration of the counter's structure
   with no initializer, which defines the counter and gives it no value, in words of its
   own. */
#include <stdint.h>

struct cursor
{
    uint32_t pos;
    uint32_t len;
};

static uint32_t length_of(struct cursor c);
static uint32_t length_of(struct cursor c)
{
    return c.len;
}

static uint32_t another_structure(const uint32_t *a, uint32_t len);
static uint32_t another_structure(const uint32_t *a, uint32_t len)
{
    struct cursor c     = { 0U, len };
    uint32_t      total = 0U;

    for (struct cursor other = { 0U, 1U }; c.pos < c.len; c.pos++)   //@ R028
    {
        total += a[ c.pos ] + other.len;
    }

    return total;
}

static uint32_t copy_handed_on(const uint32_t *a, uint32_t len);
static uint32_t copy_handed_on(const uint32_t *a, uint32_t len)
{
    struct cursor c     = { 0U, len };
    uint32_t      total = 0U;
    uint32_t      seen  = 0U;

    for (seen = length_of(c); c.pos < c.len; c.pos++)                 //@ R028
    {
        total += a[ c.pos ] + seen;
    }

    return total;
}

static uint32_t another_pointer(struct cursor *c, const uint32_t *a);
static uint32_t another_pointer(struct cursor *c, const uint32_t *a)
{
    uint32_t total = 0U;

    for (const struct cursor *view = c; c->pos < c->len; c->pos++)   //@ R028
    {
        total += a[ c->pos ] + view->len;
    }

    return total;
}

static uint32_t no_initializer(const uint32_t *a);
static uint32_t no_initializer(const uint32_t *a)
{
    uint32_t total = 0U;

    for (struct cursor c; c.pos < 4U; c.pos++)                       //@ R028
    {
        total += a[ c.pos ];
    }

    return total;
}
