/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_library_names_c90.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant in C90: names the library gained in C99, defined where the program is
   written in the earlier edition, whose library does not describe them -- C90 reserved
   the float and long double variants of its mathematical functions only as future
   library directions, which the rule leaves out. The same directives are non-compliant
   in C99 and later. The macros are in c_pp_library_names_c90.h, which nothing here
   expands, and the standard is chosen below, in excluded code, because C90 has no line
   comment to put it in. */
#include "c_pp_library_names_c90.h"

static void library_names(void);
static void library_names(void)
{
}

#if 0
//@std c90
#endif
