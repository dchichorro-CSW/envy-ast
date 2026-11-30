/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_pp_reserved_shared_header.
********************************************************************************
*/

/* R149 (20.15) non-compliant across units: reserved names in a project header both
   units read. Rule 20.15 asks a project header since 2026-10-17, and a header read by
   many units is still one finding per place -- the double underscore guard the USB
   stacks write, a vendor-style attribute macro and a library name, each marked once
   although two units define them. */
#include "reserved_shared.h"

static int32_t reserved_shared_a(void);
static int32_t reserved_shared_a(void)
{
    return (int32_t)SHARED_RESERVED_VALUE;
}
