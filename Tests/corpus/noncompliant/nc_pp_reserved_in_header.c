/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_reserved_in_header.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 non-compliant -- and every finding is in the companion header,
   nc_pp_reserved_in_header.h.

   Rule 20.15 asked the main file of a translation unit alone until 2026-10-17, when the
   user widened it to every file the project owns: a reserved name a project header
   defines or undefines is the same undefined behaviour as one the main file does, and a
   vendor's headers are answered with --no-report. Every name below was reported when
   written in the main file and none of them when written in the header. */
#include "nc_pp_reserved_in_header.h"

static int32_t reserved_in_header(void);
static int32_t reserved_in_header(void)
{
    return 0;
}
