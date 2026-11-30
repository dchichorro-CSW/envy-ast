/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_self_comparison.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/*
 * R029 non-compliant — MISRA C:2025 Rule 14.3. Two shapes whose answer is fixed
 * whatever the objects hold, and which folding cannot see:
 *
 *   - an object compared with itself -- 'x == x' always holds and 'x < x' never
 *     does -- an integer, a member, a pointer, an enumeration and a _Bool, in an if,
 *     a while and the first operand of '?:';
 *   - a _Bool compared with a value it cannot hold: it is 0 or 1, so 'flag == 2' is
 *     always false and 'flag < 2' always true.
 *
 * MISRA C++ Rule 0.0.2 asks the same through the twin. Neither shape was reported
 * until 2026-10-17. A Boolean compared with a number is chapter 10's finding as
 * well, and Clang's own graph finds the body of 'flag == 2' unreachable.
 */
#include <stdbool.h>
#include <stdint.h>

struct gauge
{
    int32_t level;
};

enum mode
{
    MODE_IDLE,
    MODE_BUSY
};

static int32_t decide(int32_t x, const struct gauge *g, const int32_t *p, bool flag,
                      enum mode m);
static int32_t decide(int32_t x, const struct gauge *g, const int32_t *p, bool flag,
                      enum mode m)
{
    int32_t result = 0;

    if (x == x)                                 /* always true */ //@ R029
    {
        result = 1;
    }

    while (g->level < g->level)                 /* never */ //@ R029
    {
        result = 2;
    }

    if (p != p)                                 /* never */ //@ R029
    {
        result = 3;
    }

    if (flag == 2)                              //@ R029 R099
    {
        result = 4;                             //@ R051
    }

    if (flag < 2)                               //@ R029 R096 R099
    {
        result = 5;
    }

    if (m != m)                                 /* never */ //@ R029
    {
        result = 6;
    }

    if (flag == flag)                           /* always true */ //@ R029
    {
        result = 7;
    }

    return (x >= x) ? result : 0;               //@ R029
}
