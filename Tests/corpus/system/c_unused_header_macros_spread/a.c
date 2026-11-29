/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_unused_header_macros_spread.
********************************************************************************
*/

/* R055 (2.5) compliant over the program's headers (the directive below asks for it): one
   header read by three units, each using a different one of its macros -- every macro is
   used by the program though no unit uses them all, which is exactly what the per-unit
   check could not say of a header and why a header's macros are asked of the whole
   program. */
//@unused-header-macros
#include "spread.h"

static int32_t spread_a(void);
static int32_t spread_a(void)
{
    return (int32_t)SPREAD_FOR_A;
}
