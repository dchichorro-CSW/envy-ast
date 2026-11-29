/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.c
* Description: Source file of the whole-program case c_defining_name_parameters.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) compliant, across units: the names defined with linkage --
   three external objects and a static one. */
#include <stdint.h>
#include "defs.h"

int32_t g_one   = 1;
int32_t g_two   = 2;
int32_t g_three = 3;

static int32_t s_hidden = 4;

int32_t defs_sum(void)
{
    return g_one + g_two + g_three + s_hidden;
}

int32_t defs_hidden(void)
{
    return s_hidden;
}
