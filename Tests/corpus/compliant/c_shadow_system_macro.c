/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shadow_system_macro.c
* Description: Compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) compliant: a system header's macros declare a parameter and two block-scope
   objects with names this file's statics already use -- 'count' and 'index'. The names
   are spelled in the system header, so they are the library's, as everything a system
   header's macro spells is: since 2026-10-18 a declaration whose name a system header's
   macro spells is not taken for one that hides, as Rules 5.8 and 5.9 no longer compare
   it (system/c_defining_name_system_macro_params). Until then each was reported where
   the macro was expanded. The same macros written in a project header are reported
   (nc_shadow_project_macro). */
#include <stdint.h>
#include "c_shadow_system_macro.h"

static int32_t count = 0;
static int32_t index = 0;

LIB_HANDLER(next_count)

static int32_t shadow_users(int32_t start);
static int32_t shadow_users(int32_t start)
{
    int32_t result = start;

    count = next_count(count);
    index = count;
    LIB_TWICE(result);
    LIB_HALVE(index);

    return result + index;
}
