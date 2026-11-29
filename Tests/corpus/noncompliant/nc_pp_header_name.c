/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_header_name.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.2 (R136).
********************************************************************************
*/

/* R136 non-compliant: the header name contains a comment-opening sequence (the
   double slash), which Rule 20.2 forbids — the behaviour of such a name is
   undefined, whatever a particular toolchain happens to make of it. */
#include "ppdir//pp_inner.h"   //@ R136

static Inner doubled(Inner value);
static Inner doubled(Inner value)
{
    return value + value;
}
