/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_compound_distinct.c
* Description: Compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 (9.4) compliant: compound literals that give every element one value. The rule is
   asked of a compound literal's list as of a declaration's, so a designated list that
   names each member once, a sparse array, the { 0 } fill and a nested list beside a
   member of its own all stay silent. */
#include <stdint.h>

struct pair
{
    int32_t first;
    int32_t second;
};

struct outer
{
    struct pair in;
    int32_t     z;
};

static int32_t once(void);
static int32_t once(void)
{
    const struct pair  a = (struct pair){ .first = 1, .second = 2 };
    const int32_t*     b = (int32_t[3]){ [0] = 1, [2] = 3 };
    const struct pair  c = (struct pair){ 0 };
    const struct outer d = (struct outer){ .in = { 1, 2 }, .z = 3 };

    return a.first + b[0] + c.second + d.z;
}
