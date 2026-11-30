/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case nc_defining_name_prototype_params.
********************************************************************************
*/

/* Parameters that name nothing a body can refer to, each spelled like a name defs.c
   defines with linkage: of a prototype nothing defines (defs.h and user.h), of a function
   type, and of the function type of a definition's own parameter -- reported on both the
   prototype and the definition that spell it. Both rules forbid reusing the name for anything
   at all, and since 2026-10-18 these are compared too. Renaming the parameter is the
   compliant form, which c_defining_name_parameters holds. */
#include <stdint.h>
#include "defs.h"
#include "user.h"

typedef int32_t (*visit_t)(int32_t g_two);                          //@ R070

static int32_t apply(int32_t (*step)(int32_t g_three), int32_t value);  //@ R070
static int32_t apply(int32_t (*step)(int32_t g_three), int32_t value)   //@ R070
{
    return step(value);
}

static int32_t twice(int32_t value);
static int32_t twice(int32_t value)
{
    return value * 2;
}

int32_t user_total(void)
{
    const visit_t visitor = &twice;

    return apply(&twice, 1) + visitor(2) + g_one + g_two + g_three + defs_sum() +
           defs_hidden();
}
