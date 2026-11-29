/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.c
* Description: Source file of the whole-program case nc_defining_name_parameters.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) non-compliant, across units: the names defined with linkage.
   Nothing here is at fault -- the rules report the reuse. */
#include <stdint.h>
#include "defs.h"

int32_t g_one = 1;
int32_t g_two = 2;

static int32_t s_hidden = 3;

int32_t defs_sum(void)
{
    return g_one + g_two + s_hidden;
}

int32_t defs_hidden(void)
{
    return s_hidden;
}
