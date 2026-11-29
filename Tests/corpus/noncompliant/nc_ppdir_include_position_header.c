/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_include_position_header.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.1 (R135).
********************************************************************************
*/

/* R135 non-compliant, three times, in nc_ppdir_include_position_header.h -- a header's
   includes judged against the header's own text, as the amplification asks: the rule
   is applied to the contents of a FILE before preprocessing, so an include after the
   header's own code is a finding in that header, whatever includes it. This file's
   includes are all first. */
#include <stdint.h>
#include "nc_ppdir_include_position_header.h"

static position_t position_next(position_t value);
static position_t position_next(position_t value)
{
    return value + 1;
}
