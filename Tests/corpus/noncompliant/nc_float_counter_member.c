/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_member.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant (Rule 14.1): the counter is a member of a structure, or an array
   element -- the definition before chapter 14 names both -- and it may decide the end of the
   loop through a break rather than through the controlling expression. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

struct gauge_t
{
    float32_t level;
    uint32_t  ticks;
};

static void fill(struct gauge_t *g, float32_t samples[ 4 ]);
static void fill(struct gauge_t *g, float32_t samples[ 4 ])
{
    for (g->level = 0.0F; g->level < 1.0F; g->level += 0.25F)  //@ R027
    {
        g->ticks = g->ticks + 1U;
    }

    while (g->ticks != 0U)           //@ R027
    {
        samples[ 0 ] = samples[ 0 ] + 0.5F;
        if (samples[ 0 ] > 9.0F)
        {
            break;
        }
    }
}
