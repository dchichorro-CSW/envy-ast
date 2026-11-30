/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_self_comparison_ok.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/*
 * R029 compliant — MISRA C:2025 Rule 14.3. Each of these comparisons can come out
 * either way, so none is invariant:
 *
 *   - a floating object compared with itself is false when it holds a NaN, which is
 *     what 'd != d' asks;
 *   - a volatile object is read twice, and the two reads may differ;
 *   - two different objects, or two different members of one object, or one element
 *     and another;
 *   - a _Bool compared with a value it can hold.
 */
#include <stdbool.h>
#include <stdint.h>

typedef float float32_t;

struct span
{
    int32_t low;
    int32_t high;
};

static int32_t decide(float32_t d, const volatile int32_t *reading, int32_t a, int32_t b,
                      const struct span *s, const int32_t values[ 4 ], bool flag);
static int32_t decide(float32_t d, const volatile int32_t *reading, int32_t a, int32_t b,
                      const struct span *s, const int32_t values[ 4 ], bool flag)
{
    int32_t result = 0;

    if (d != d)
    {
        result = 1;
    }

    if (*reading == *reading)                   //@ R117
    {
        result = 2;
    }

    if (a == b)
    {
        result = 3;
    }

    if (s->low < s->high)
    {
        result = 4;
    }

    if (values[ 0 ] == values[ 1 ])
    {
        result = 5;
    }

    if (flag == true)
    {
        result = 6;
    }

    return result;
}
