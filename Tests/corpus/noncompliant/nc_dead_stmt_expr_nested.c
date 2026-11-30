/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dead_stmt_expr_nested.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (2.2) non-compliant: a statement expression nested as the last statement of
   another hands its value on, and where the outer one is itself discarded that value
   goes nowhere -- so the last operation of the inner one is dead, as it would be with
   one statement expression alone. A nested one that is not the last statement, or that
   sits in a comma's left operand, is discarded whatever the outer one does. The macro
   pair below is used only as a statement, and its findings are at the definitions: the
   inner statement expression and its last operation in MIN2, the outer one in
   CLAMP_HIGH. The comma is Rule 12.3's (R045). */
#include <stdint.h>

#define MIN2( a, b ) ({ const int32_t a_ = ( a ); const int32_t b_ = ( b ); ( a_ < b_ ) ? a_ : b_; })   //@ R202 R052 R052
#define CLAMP_HIGH( x ) ({ const int32_t x_ = ( x ); MIN2( x_, 9 ); })   //@ R202 R052

static int32_t nested(int32_t t);
static int32_t nested(int32_t t)
{
    ({ ({ const int32_t a = t; a + 1; }); });   //@ R202 R202 R052 R052 R052

    CLAMP_HIGH( t );

    const int32_t kept = ({ (({ const int32_t b = t; b * 2; }), t); });   //@ R202 R202 R052 R045

    return kept;
}
