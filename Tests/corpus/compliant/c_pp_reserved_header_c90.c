/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_reserved_header_c90.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant: names C99 introduced, defined in a project header of a C90 unit --
   c_pp_reserved_header_c90.h. They are no library names of C90's, in a header as in the
   main file. C90 has no line comment, so the standard is chosen in code the preprocessor
   excludes. */
#if 0
//@std c90
#endif
#include "c_pp_reserved_header_c90.h"

static void reserved_header_c90(void);
static void reserved_header_c90(void)
{
}
