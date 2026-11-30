/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_unused_header_macros_by_name.
********************************************************************************
*/

/* R055 (2.5) compliant over the program's headers (the directive below asks for it): a
   use is matched by NAME across the program. names.h's NAMED_IN_B is expanded nowhere
   under the definition names.h gives it, but b.c, which never reads names.h, defines and
   expands a macro of that name; and TESTED_BY_OTHER_HEADER is tested by the #ifndef of a
   header only b.c reads. Matching by name is what keeps every include guard and every
   configuration switch from being a finding, and it can only lose a finding, never invent
   one. */
//@unused-header-macros
#include "names.h"

static int32_t by_name_a(void);
static int32_t by_name_a(void)
{
    return 0;
}
