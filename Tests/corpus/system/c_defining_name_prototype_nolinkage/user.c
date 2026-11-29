/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case c_defining_name_prototype_nolinkage.
********************************************************************************
*/

/* A local named like the prototype parameters, a function type's parameters named like a
   member and a block-scope static, and the objects defs.c defines read from here, so
   that each is used beyond its own file. */
#include <stdint.h>
#include "defs.h"

static int32_t measure(int32_t width, int32_t calls);
static int32_t measure(int32_t width, int32_t calls)
{
    return width + calls;
}

int32_t user_total(void)
{
    const struct extent shape    = { 2, 3 };
    const measure_t     measurer = &measure;
    int32_t             index    = 1;

    index = index + defs_scaled(index, defs_count());

    return measurer(shape.width, index) + defs_area(&shape) + g_rate + g_limit;
}
