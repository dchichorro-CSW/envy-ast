/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_eval_order_member.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 non-compliant (Rule 13.2): the object a modification and a second access meet on is a
   member, reached the same way both times. The clauses about one object were answered by
   comparing variables until 2026-10-16, so none of these was reported. */
#include <stdint.h>

struct reg_t
{
    uint32_t a;
    uint32_t n;
    uint32_t buf[ 4 ];
    struct reg_t *next;
};

static void two(uint32_t x, uint32_t y);
static void two(uint32_t x, uint32_t y)
{
    (void)x;
    (void)y;
}

static void member_twice(struct reg_t s, struct reg_t r, struct reg_t *pr);
static void member_twice(struct reg_t s, struct reg_t r, struct reg_t *pr)
{
    s.a = s.a++;                     //@ R117 R118
    r.n = r.n = 0U;                  //@ R117 R119
    two(pr->n++, pr->n);             //@ R117 R118
    pr->next->n = pr->next->n++;     //@ R117 R118
    (void)s;
    (void)r;
}
