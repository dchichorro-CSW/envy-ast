/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.c
* Description: Source file of the whole-program case nc_defining_name_other_kinds.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) non-compliant, across units: the names defined with linkage.
   Nothing here is at fault -- the rules report the reuse. */
#include <stdint.h>
#include "defs.h"

int32_t g_alpha = 1;
int32_t g_beta  = 2;
int32_t g_gamma = 3;
int32_t g_delta = 4;
int32_t g_eps   = 5;

static int32_t s_count = 0;

int32_t defs_total(void)
{
    return g_alpha + g_beta + g_gamma + g_delta + g_eps + s_count;
}

int32_t defs_count(void)
{
    return s_count;
}
