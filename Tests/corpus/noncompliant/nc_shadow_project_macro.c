/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadow_project_macro.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) non-compliant: a project header's macros declare a parameter and a
   block-scope object hiding 'count' and 'index', this file's statics, and a system
   header's macros are given the names of a parameter and a local by this file. Each name
   is spelled in the project, so each hiding is the project's and is reported where the
   macro is expanded; a name a system header's macro spells itself is not
   (c_shadow_system_macro). */
#include <stdint.h>
#include "nc_shadow_project_macro.h"
#include "nc_shadow_project_macro_vendor.h"

static int32_t count = 0;
static int32_t index = 0;

PROJECT_HANDLER(next_count)                     //@ R065
LIB_HANDLER_NAMED(other_count, count)           //@ R065

static int32_t shadow_users(int32_t start);
static int32_t shadow_users(int32_t start)
{
    int32_t result = start;

    count = next_count(count) + other_count(count);
    index = count;
    PROJECT_TWICE(result);                      //@ R065
    LIB_TWICE_NAMED(index, result);             //@ R065

    return result + index;
}
