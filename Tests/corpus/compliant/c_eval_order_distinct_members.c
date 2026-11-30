/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_eval_order_distinct_members.c
* Description: Compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 compliant (Rule 13.2): two different members of one structure are two objects, so a
   modification of one and an access to the other do not meet. Rule 13.3 still asks for the
   increments to stand alone, which is its own finding. */
#include <stdint.h>

struct pair_t
{
    uint32_t a;
    uint32_t b;
};

static void distinct(struct pair_t s, struct pair_t *ps, const struct pair_t *pt);
static void distinct(struct pair_t s, struct pair_t *ps, const struct pair_t *pt)
{
    s.a = s.b++;                     //@ R118
    s.a = s.b;
    ps->a = pt->a;
    ps->a = ps->b + 1U;
    (void)s;
}
