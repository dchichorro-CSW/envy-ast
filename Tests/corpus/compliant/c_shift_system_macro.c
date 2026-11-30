/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shift_system_macro.c
* Description: Compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 (12.2) compliant: every shift here is spelled inside a system header's macro, so it
   is the library's writing rather than the project's, though the expansion is on these
   lines. The essential width of a constant made such shifts reachable -- seven is eight
   bits wide, and shifting it by sixteen passes that width -- and none of it is code the
   project can change. A project macro doing the same is reported (c_shift_essential_width,
   nc_shift_essential_width). */
#include <stdint.h>
#include "c_shift_system_macro.h"

static int32_t vendor_code(int32_t x);
static int32_t vendor_code(int32_t x)
{
    return VENDOR_CODE(x);
}

static uint32_t vendor_bit(void);
static uint32_t vendor_bit(void)
{
    return VENDOR_BIT(20U);
}

static uint32_t vendor_tag(void);
static uint32_t vendor_tag(void)
{
    return VENDOR_TAG(0x41U);
}
