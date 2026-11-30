/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_incr_with_call.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.3 (R118).
********************************************************************************
*/

/* R118 non-compliant: a function call counts as a side effect for this rule, so
   an increment in the same full expression as a call is flagged — including the
   case where the call sits in a branch of ?: that is not taken, since the rule
   judges every sub-expression as if it were evaluated. */

#include "nc_incr_with_call.h"

static int mixed(int seed);   //@ R207 R207
static int mixed(int seed)   //@ R207 R207
{
    int n = seed;   //@ R207
    int r;   //@ R207

    consume(n++);   //@ R118

    r = probe() + --n;   //@ R118

    r = (r > 0) ? 0 : probe() + n++;   //@ R114 R118

    return r + n;
}
