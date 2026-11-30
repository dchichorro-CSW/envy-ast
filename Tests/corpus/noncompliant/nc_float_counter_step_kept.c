/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_step_kept.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant (Rule 14.1): a floating counter whose step nothing passes by on an
   iteration that goes round. A continue after the step, a break before it -- which leaves
   the loop rather than skipping part of an iteration -- and a label before it that a jump
   goes back to all leave the step taken on every iteration, so the object is still the
   loop's counter. */
#include <stdbool.h>
#include <stdint.h>

typedef float float32_t;

static bool skip(uint32_t k);
static bool skip(uint32_t k)
{
    return (k % 3U) == 0U;
}

static float32_t continue_after_step(void);
static float32_t continue_after_step(void)
{
    float32_t x = 0.0f;
    uint32_t  k = 0U;

    while (x < 10.0f)                      //@ R027
    {
        x += 1.0f;
        if (skip(k))
        {
            continue;
        }
        k++;
    }

    return x;
}

static float32_t break_before_step(void);
static float32_t break_before_step(void)
{
    float32_t x = 0.0f;
    uint32_t  k = 0U;

    while (x < 10.0f)                      //@ R027
    {
        k++;
        if (skip(k))
        {
            break;
        }
        x += 1.0f;
    }

    return x;
}

static float32_t label_before_step(void);
static float32_t label_before_step(void)
{
    float32_t x = 0.0f;
    uint32_t  k = 0U;

    do                                     //@ R027
    {
    again:
        k++;
        if (skip(k) && (k < 100U))
        {
            goto again;                    //@ R002 R003
        }
        x += 0.5f;
    } while (x < 5.0f);

    return x;
}
