/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case nc_defining_name_parameters.
********************************************************************************
*/

/* Refers to every object and function the other files define with external linkage,
   so that each is used beyond its own file. */
#include <stdint.h>
#include "defs.h"
#include "params.h"

static int32_t user_total(void);
static int32_t user_total(void)
{
    return g_one + g_two + defs_sum() + defs_hidden() + second(2) + params_total();
}
