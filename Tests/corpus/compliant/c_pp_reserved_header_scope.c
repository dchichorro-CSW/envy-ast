/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_reserved_header_scope.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant: Rule 20.15 in headers, where it has asked since
   2026-10-17, and three things it must still not report there.

   c_pp_reserved_header_scope.h is the project's own: its names reserve nothing -- an
   underscore that does not begin a name, a name that only begins like a library one --
   and the one reserved name it writes is in code the preprocessor excludes, which
   defines nothing. c_pp_reserved_header_scope_vendor.h defines and undefines reserved
   names after a pragma that makes it a system header: a standard header's directives
   are the implementation's, and Rule 20.15 stops at it as reporting scope does. */
#include "c_pp_reserved_header_scope.h"
#include "c_pp_reserved_header_scope_vendor.h"

static int32_t reserved_header_scope(void);
static int32_t reserved_header_scope(void)
{
    return (int32_t)(HDR_NAME_OK + VENDOR_SCOPE_VALUE);
}
