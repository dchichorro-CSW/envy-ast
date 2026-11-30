/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dead_stmt_expr_nested.c
* Description: Compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (2.2) compliant: a statement expression that is the last statement of another
   one hands its value on to it, so it is used exactly when the outer one is -- and the
   outer one here is stored, passed, returned or cast to void. Composing two GNU macros
   is the ordinary way to get this shape, CLAMP_LOW ending in MAX2; until 2026-10-17 the
   inner value was asked of its statement position alone, read as discarded, and its
   last statement reported at MAX2's definition. Statement expressions are Dir 1.2's,
   and each is marked for it. */
#include <stdint.h>

#define MAX2( a, b ) ({ const int32_t a_ = ( a ); const int32_t b_ = ( b ); ( a_ > b_ ) ? a_ : b_; })   //@ R202
#define CLAMP_LOW( x ) ({ const int32_t x_ = ( x ); MAX2( x_, 0 ); })   //@ R202

static int32_t consume(int32_t v);
static int32_t consume(int32_t v)
{
    return v;
}

static int32_t nested(int32_t t);
static int32_t nested(int32_t t)
{
    const int32_t clamped = CLAMP_LOW( t );
    const int32_t stored  = ({ ({ const int32_t a = t; a + 1; }); });   //@ R202 R202
    const int32_t passed  = consume(({ ( ({ const int32_t b = t; b * 2; }) ); }));   //@ R202 R202

    (void)({ ({ const int32_t c = t; c - 1; }); });   //@ R202 R202

    return ({ ({ const int32_t d = clamped + stored; d + passed; }); });   //@ R202 R202
}
