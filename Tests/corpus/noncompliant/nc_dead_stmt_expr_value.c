/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dead_stmt_expr_value.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (2.2) non-compliant: a statement expression's value is the value of its last
   expression only where something takes it. Discarded whole, the construct computes a
   value nobody reads, and so does its last expression -- both are reported, the
   statement and the operation it ends with. A statement before the last is asked as any
   statement is, whether the construct's value is used or not. */
#include <stdint.h>

static int32_t values(int32_t t);
static int32_t values(int32_t t)
{
    ({ const int32_t u = t; u + 1; });          //@ R202 R052 R052

    const int32_t used = ({ t * 2; t; });       //@ R202 R052

    const int32_t inner = ({ ({ const int32_t k = t; k - 1; }); t; });   //@ R202 R202 R052 R052

    return used + inner;
}
