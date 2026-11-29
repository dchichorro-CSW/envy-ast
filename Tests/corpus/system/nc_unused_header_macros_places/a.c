/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_unused_header_macros_places.
********************************************************************************
*/

/* R055 (2.5) non-compliant over the program's headers (the directive below asks for
   it): one name defined in two headers, and used in neither unit, is a finding at each
   place; and a name only another macro's PARAMETER spells is not a use of it, a
   parameter being replaced before anything is expanded. */
//@unused-header-macros
#include "left.h"
#include "right.h"

static int32_t places_a(void);
static int32_t places_a(void)
{
    return (int32_t)TAKE_ONE(2U);
}
