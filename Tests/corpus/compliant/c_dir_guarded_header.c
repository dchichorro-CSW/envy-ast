/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dir_guarded_header.c
* Description: Compliant case for MISRA C:2025 Dir 4.10 (R210).
********************************************************************************
*/

/* R210 compliant: both headers take a precaution against repeated inclusion — one
   with an include guard, the other with a pragma — and the two guard identifiers do
   not collide. Including the same header twice is harmless as a result. */
#include "guarded.h"
#include "pragma_once.h"
#include "guarded.h"

static Counter combine(Counter left, Marker right);
static Counter combine(Counter left, Marker right)
{
    return left + right;
}
