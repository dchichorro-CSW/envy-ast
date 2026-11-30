/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_eval_order_value_read.c
* Description: Compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 compliant (Rule 13.2): a member read that is part of computing the value stored into
   it is what the rule allows, as it allows 'x = x + 1'. */
#include <stdint.h>

struct ring_t
{
    uint32_t n;
    uint32_t m;
    uint32_t buf[ 4 ];
};

static void stores(struct ring_t *pr, struct ring_t r);
static void stores(struct ring_t *pr, struct ring_t r)
{
    pr->n = pr->n + 1U;
    r.n += r.n;
    r.n = r.buf[ r.n ];
    pr->buf[ 0 ] = pr->buf[ 0 ] | 1U;
    (void)r;
}
