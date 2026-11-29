/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_header_scope.c
* Description: Compliant C case: preprocessor header scope.
********************************************************************************
*/

/* R059 R060 R062 R066 R080 R081 R135 R138 R139 R141 R142 R143 R144 R145 R147 R149
   compliant, in two headers of different standing.

   c_pp_header_scope.h is the project's own and is judged like this file: it holds the
   compliant form of what nc_pp_header_scope.h gets wrong -- its includes come before
   any code, its comments open nothing, its macros are named and parenthesised as the
   rules ask, its conditions are 0 or 1 and name defined identifiers.

   c_pp_header_scope_vendor.h writes every one of the non-compliant forms after a
   pragma that makes the rest of it a system header. A standard header's directives
   are the implementation's, so the widened scope stops at it exactly as reporting
   scope does on the syntax tree. */
#include "c_pp_header_scope.h"
#include "c_pp_header_scope_vendor.h"

static vendor_count_t scope_tripled(scope_count_t value);
static vendor_count_t scope_tripled(scope_count_t value)
{
    return (value + value) + value;
}
