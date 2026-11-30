/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: params.c
* Description: Source file of the whole-program case nc_defining_name_parameters.
********************************************************************************
*/

/* The parameters of three function definitions, each named like an object defs.c
   defines with linkage -- two external, one internal -- so each reuses a name the
   program gives to something with linkage. A body refers to the parameter by that name,
   which is the reuse the rules exist to prevent. Each definition's prototype spells the
   same parameter and is reported as well since 2026-10-18, the user's decision; from
   the review of 2026-10-17 until then only a parameter of a definition was compared. */
#include <stdint.h>
#include "params.h"

static int32_t first(int32_t g_one);             //@ R070
static int32_t first(int32_t g_one)              //@ R070
{
    return g_one;
}

int32_t second(int32_t g_two)                    //@ R070
{
    return g_two;
}

static int32_t third(int32_t s_hidden);          //@ R071
static int32_t third(int32_t s_hidden)           //@ R071
{
    return s_hidden;
}

int32_t params_total(void)
{
    return first(1) + third(3);
}
