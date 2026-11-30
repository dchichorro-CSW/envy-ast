/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_include_form.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.3 (R137).
********************************************************************************
*/

/* R137 non-compliant: what follows the directive is not a header name and nothing more,
   once its macros are replaced.

   The first is MISRA's own `#include FILENAME`: the macro leaves bare tokens, the
   compiler refuses the directive, and until 2026-10-16 nothing was reported, because no
   inclusion callback ever ran. The others leave something after the header name -- a
   second string literal, a stray token, a macro that expands to one -- which the
   implementation drops or not as it chooses. The second string literal was reported
   before; the rest were not.

   The pragma is NOT a finding although the compiler refuses its file name with the same
   diagnostic: it is not an include directive, which is all this rule is about. */
#include <stdint.h>

#define IF_BARE ppdir/pp_inner.h
#include IF_BARE                                        //@ R137

#define IF_TWO "ppdir/pp_inner.h" "pp_inner.h"
#include IF_TWO                                         //@ R137

#include <stddef.h> extra                               //@ R137

#define IF_TRAILING if_tail
#include "ppdir/pp_inner.h" IF_TRAILING                 //@ R137

#pragma GCC dependency ppdir/pp_inner.h

static int32_t include_form(void);
static int32_t include_form(void)
{
    return 0;
}
