/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_member_counter.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant (Rule 14.2): a member or an array element is a loop counter as a
   variable is, and the body must leave it alone; and an update clause that also changes a
   member the condition never tests is changing something that is not the counter. */
#include <stdint.h>

struct cursor_t
{
    uint32_t i;
    uint32_t seen;
};

static void scan(struct cursor_t *c, uint32_t idx[ 2 ], uint32_t n);
static void scan(struct cursor_t *c, uint32_t idx[ 2 ], uint32_t n)
{
    uint32_t k;

    for (c->i = 0U; c->i < n; c->i++)                  //@ R028
    {
        c->i++;
    }

    for (idx[ 0 ] = 0U; idx[ 0 ] < n; idx[ 0 ]++)        //@ R028
    {
        idx[ 0 ] = idx[ 0 ] + 2U;
    }

    for (k = 0U; k < n; k++, c->seen++)                  //@ R028 R045 R118
    {
    }
}
