/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case c_defining_name_parameters.
********************************************************************************
*/

/* Parameters of a prototype nothing defines (defs.h and user.h), of a function type, and
   of the function type of a definition's own parameter, each given a name nothing in the
   program defines with linkage. Since 2026-10-18 these parameters are compared like any
   other identifier, the user's decision; this group held the four shapes spelled like
   defs.c's names while that waited on the user, and nc_defining_name_prototype_params
   holds them now. Renaming is the compliant form, and costs nothing: such a parameter
   names nothing a body can refer to. Two prototypes, and two function types, may share a
   parameter name -- none of them has linkage. */
#include <stdint.h>
#include "defs.h"
#include "user.h"

typedef int32_t (*visit_t)(int32_t item);

static int32_t apply(int32_t (*step)(int32_t amount), int32_t value);
static int32_t apply(int32_t (*step)(int32_t amount), int32_t value)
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
