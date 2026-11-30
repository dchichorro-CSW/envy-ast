/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.c
* Description: Source file of the whole-program case c_defining_name_other_kinds.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) compliant, across units: names with linkage, and nothing
   anywhere else in the program spelled like them. */
#include <stdint.h>
#include "defs.h"

int32_t g_total = 1;

static int32_t s_local_total = 2;

int32_t defs_total(void)
{
    return g_total + s_local_total;
}

int32_t defs_local(void)
{
    return s_local_total;
}
