/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_float_counter_skipped.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant (Rule 14.1): a floating object a loop steps only on the iterations that
   reach the step. A continue before the step, or a goto over it, passes it by on some
   iterations, so the object does not change on each one and is not a loop counter -- the
   same reason a step under an if is not one (c_float_counter_conditional). All three were
   reported until 2026-10-17, the message saying the object moved on every iteration. */
#include <stdbool.h>
#include <stdint.h>

typedef float float32_t;

static bool skip(uint32_t k);
static bool skip(uint32_t k)
{
    return (k % 3U) == 0U;
}

static float32_t continue_before_step(void);
static float32_t continue_before_step(void)
{
    float32_t x = 0.0f;
    uint32_t  k = 0U;

    while (x < 10.0f)
    {
        k++;
        if (skip(k))
        {
            continue;
        }
        x += 1.0f;
    }

    return x;
}

static float32_t goto_over_step(void);
static float32_t goto_over_step(void)
{
    float32_t x = 0.0f;
    uint32_t  k = 0U;

    do
    {
        k++;
        if (skip(k))
        {
            goto next;                     //@ R002
        }
        x += 0.25f;
    next:
        k++;
    } while (x < 5.0f);

    return x;
}

static float32_t continue_in_for(void);
static float32_t continue_in_for(void)
{
    float32_t y = 0.0f;
    uint32_t  i = 0U;

    for (i = 0U; y < 5.0f; i++)          //@ R028
    {
        if (skip(i))
        {
            continue;
        }
        y += 0.5f;
    }

    return y;
}
