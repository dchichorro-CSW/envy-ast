/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_first_clause_forms.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) compliant: first clauses that set or define the loop counter, in
   every form the first clause is read in -- an assignment among the operands of a
   comma, the counter defined second in a declaration of several objects, a member and
   an array element as the counter, a pointer walk, and an empty first clause with the
   counter set before the loop. The comma is Rule 12.3's (R045), which advises against
   the operator wherever it is written. */
#include <stddef.h>
#include <stdint.h>

struct cursor
{
    uint32_t count;
};

struct link
{
    struct link *next;
};

static uint32_t forms(const uint32_t *a, uint32_t len, struct cursor *c,
                      const struct link *head, uint32_t slot[ 2 ]);
static uint32_t forms(const uint32_t *a, uint32_t len, struct cursor *c,
                      const struct link *head, uint32_t slot[ 2 ])
{
    uint32_t           total = 0U;
    uint32_t           i;
    uint32_t           mark;
    const struct link *p;

    for (mark = 1U, i = 0U; i < len; i++)        //@ R045
    {
        total += a[ i ] * mark;
    }

    for (uint32_t limit = len, j = 0U; j < limit; j++)
    {
        total += a[ j ];
    }

    for (c->count = 0U; c->count < len; c->count++)
    {
        total += a[ c->count ];
    }

    for (slot[ 0 ] = 0U; slot[ 0 ] < len; slot[ 0 ]++)
    {
        total += slot[ 0 ];
    }

    for (p = head; p != NULL; p = p->next)
    {
        total += 1U;
    }

    i = len;
    for (; i > 0U; i--)
    {
        total += a[ i - 1U ];
    }

    return total;
}
