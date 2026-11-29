/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case nc_defining_name_other_kinds.
********************************************************************************
*/

/* Refers to every object defs.c defines, so that each is used beyond its own file. */
#include <stdint.h>
#include "defs.h"
#include "reuse.h"

static int32_t user_total(void);
static int32_t user_total(void)
{
    return g_alpha + g_beta + g_gamma + g_delta + g_eps + defs_total() + defs_count() +
           reuse_total() + reuse_again();
}
