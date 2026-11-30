/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dead_stmt_expr_value.c
* Description: Compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (2.2) compliant: the last expression of a statement expression is the value of
   the whole construct, so where that value is used it is not discarded -- stored, passed,
   returned, or cast to void, which Exception 1 counts as using the operand. Until
   2026-10-17 each of these was reported as a statement whose value nobody wanted, the
   MAX2 below at its definition. Statement expressions are Dir 1.2's, and each is marked
   for it. */
#include <stdint.h>

#define MAX2( a, b ) ({ const int32_t a_ = ( a ); const int32_t b_ = ( b ); ( a_ > b_ ) ? a_ : b_; })   //@ R202

static int32_t consume(int32_t v);
static int32_t consume(int32_t v)
{
    return v;
}

static int32_t values(int32_t t);
static int32_t values(int32_t t)
{
    const int32_t stored = ({ const int32_t u = t; u + 1; });     //@ R202
    const int32_t passed = consume(({ const int32_t w = t; w * 2; }));    //@ R202

    (void)({ const int32_t z = t; z - 1; });    //@ R202

    return MAX2( stored, passed );
}
