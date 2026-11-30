/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_library_macro_names.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant: macro names the library clause does not describe.

   A name the Standard lists only under future library directions is outside the rule --
   the guideline's own example is 'isneg', and 'memory_size' is the same shape for
   <string.h> -- and so is NDEBUG, which no standard header defines. The macros are in
   c_pp_library_macro_names.h, which nothing here expands. */
#include <stdint.h>
#include "c_pp_library_macro_names.h"

static int32_t library_names(void);
static int32_t library_names(void)
{
    return 0;
}
