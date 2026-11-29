/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_no_trigraph.c
* Description: Compliant case for MISRA C:2025 Rule 4.2 (R062).
********************************************************************************
*/

/* R062 compliant: question marks that do not form a trigraph, and the digraphs the
   rule explicitly permits.

   Only nine third characters make a trigraph: = ( /) ' < ! > and -. A pair of
   question marks followed by anything else — a space, a letter, a closing quote — is
   just two question marks. The digraphs <: :> <% %> are tokens rather than character
   replacements, so the rule leaves them alone. */

#include "c_no_trigraph.h"

static void emit(void);
static void emit(void)
{
    const char *asking  = "Really?? Are you sure??";
    const char *ternary = "a ? b : c";
    int         values<:4:> = { 1, 2, 3, 4 }; //@ R207

    take(asking);
    take(ternary);
    take((values<:0:> == 1) ? asking : ternary);
}
