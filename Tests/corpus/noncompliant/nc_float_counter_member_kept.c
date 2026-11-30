/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_member_kept.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant (Rule 14.1): a floating member or element nothing else can reach. A
   sibling member is written, the pointer the member is reached through is tested and
   followed, a sibling's address is the only one taken, and another element of the array
   is written -- none of which changes the counter or turns it into another object, so it
   is still the loop's. */
#include <stddef.h>
#include <stdint.h>

typedef float float32_t;

typedef struct
{
    float32_t level;
    float32_t rate;
} gauge_t;

static void note_rate(float32_t *rate);
static void note_rate(float32_t *rate)
{
    *rate = 1.0f;
}

static void sibling_written(gauge_t *g);
static void sibling_written(gauge_t *g)
{
    while (g->level < 1.0f)                      //@ R027
    {
        g->level += 0.25f;
        g->rate = 2.0f;
    }
}

static void pointer_tested(gauge_t *g);
static void pointer_tested(gauge_t *g)
{
    while ((g != NULL) && (g->level < 1.0f))     //@ R027
    {
        g->level += 0.25f;
    }
}

static float32_t sibling_address(void);
static float32_t sibling_address(void)
{
    gauge_t s = { 0.0f, 0.0f };

    while (s.level < 1.0f)                       //@ R027
    {
        s.level += 0.25f;
        note_rate(&s.rate);
    }

    return s.level;
}

static float32_t other_element(void);
static float32_t other_element(void)
{
    float32_t arr[2] = { 0.0f, 0.0f };

    while (arr[1] < 1.0f)                        //@ R027
    {
        arr[1] += 0.25f;
        arr[0] = 3.0f;
    }

    return arr[0];
}
