/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_define_defined_header.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 non-compliant: the operator that tests whether a macro is defined, defined and
   undefined in a project header -- nc_pp_define_defined_header.h, where both findings
   are. The compiler refuses both directives and the refusal is read on the diagnostic
   surface; until 2026-10-17 it was read in the main file alone. */
#include "nc_pp_define_defined_header.h"

static int32_t define_defined_header(void);
static int32_t define_defined_header(void)
{
    return 0;
}
