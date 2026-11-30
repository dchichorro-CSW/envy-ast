/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_assign_in_condition.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.4 (R119).
********************************************************************************
*/

/* R119 non-compliant: an assignment whose value drives a control statement. The
   first is the classic typo — '=' where '==' was meant — which compiles silently;
   because the condition is then an assignment rather than a comparison, R030 sees
   a controlling expression that is not essentially Boolean, and reports it too.

   The rule applies even where the sub-expression is not evaluated, so an
   assignment placed in the short-circuited right operand of '||' is flagged — and
   that is Rule 13.5's defect at the same time, since the operand is evaluated only
   when the left one does not already settle the answer. */

#include "nc_assign_in_condition.h"

static int drive(int start, int bound);   //@ R207 R207 R207
static int drive(int start, int bound)   //@ R207 R207 R207
{
    int flag  = start;   //@ R207
    int limit = bound;   //@ R207
    int n     = 0;   //@ R207

    if (flag = 0)   //@ R030 R119
    {
        n = 1;
    }

    if ((limit > 0) || (flag = 1))   //@ R096 R119 R120
    {
        n = 2;
    }

    while ((n = fetch()) > limit)   //@ R119
    {
        limit = limit + 1;
    }

    return n + flag;
}
