/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.c
* Description: Source file of the whole-program case c_defining_name_prototype_nolinkage.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) compliant, across units: the names defined with linkage are
   g_rate, g_limit and s_total, and no parameter anywhere takes one of them. */
#include <stdint.h>
#include "defs.h"

int32_t g_rate  = 2;
int32_t g_limit = 9;

static int32_t s_total = 0;

int32_t defs_area(const struct extent* shape)
{
    s_total = s_total + (shape->width * shape->height);

    return s_total;
}

int32_t defs_count(void)
{
    static int32_t calls = 0;

    calls = calls + 1;

    return calls + s_total;
}

int32_t defs_scaled(int32_t index, int32_t calls)
{
    return (index * g_rate) + calls;
}
