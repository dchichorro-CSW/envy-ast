/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_string_literal_reach.c
* Description: Compliant case for MISRA C:2025 Rule 7.4 (R079).
********************************************************************************
*/

/* R079 (Rule 7.4) — a string literal reaching the places nc_string_literal_reach.c covers,
   spelled the way the rule asks for.

   The last two are the ones that keep the detector off ordinary code. A variadic call has no
   declared parameter for the arguments past the ones it names, so there is no target type to
   judge and those are passed over rather than guessed at — printf's own format parameter is
   declared const and is never the finding. And an array initialised from a literal holds a
   copy of its own, so writing to it is not a write to the literal. */

#include <stdint.h>

extern void takes_const(const char* text);  //@ R088
extern void takes_variadic(const char* format, ...); //@ R088

static const char* returns_const(void);
static const char* returns_const(void)
{
    return "literal";
}

void string_literal_reach_compliant(void);  //@ R088
void string_literal_reach_compliant(void)
{
    takes_const("literal");

    /* Past the declared parameters there is no target type to judge. */
    takes_variadic("%s", "literal");

    /* An array of its own, initialised from the text, and writable because the array is
       the object rather than the literal. */
    char own[16] = "0123456789";

    own[0] = '*';

    takes_const(own);
    takes_const(returns_const());
}
