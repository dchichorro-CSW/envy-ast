/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_string_literal_reach.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.4 (R079).
********************************************************************************
*/

/* R079 (Rule 7.4) — the three places a string literal reaches an object that could modify
   it, other than the assignment and the initialiser that were already covered.

   Passing one as an argument is the case real code meets: a logging API declared with a
   plain char* parameter takes a literal at every call site, and writing through that
   parameter is undefined. Returning one hands the same pointer to the caller. Writing into
   the literal itself is the undefined behaviour arrived at with no object in between. */

#include <stdint.h>

extern void takes_mutable(char* text);      //@ R088
extern void takes_const(const char* text);  //@ R088

static char* returns_mutable(void);
static char* returns_mutable(void)
{
    return "literal";           //@ R079
}

void string_literal_reach(void);            //@ R088
void string_literal_reach(void)
{
    /* The parameter is not const-qualified, so the callee may write through it. */
    takes_mutable("literal");   //@ R079

    /* The compliant spelling of the same call. */
    takes_const("literal");

    /* A write into the literal, with no pointer object in between. */
    "0123456789"[0] = '*';      //@ R079

    (void) returns_mutable();
}
