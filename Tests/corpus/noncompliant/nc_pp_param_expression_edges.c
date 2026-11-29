/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_param_expression_edges.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: parameters beside the shapes c_pp_param_not_expression.c holds,
   that ARE expressions and are not delimited -- the boundary of each exception.

   An operand of a cast, a function called through a parameter after a cast, an
   operand of sizeof without parentheses, a multiplication (the '*' is followed by an
   operand, not by ')' or ','), and a parameter beside a call's argument list rather
   than between two operands. Nothing expands the macros, so Rule 2.5 reports each. */
#include <iso646.h>
#include <stdint.h>

#define PE_CAST(t, v)      ((t)v)                       //@ R055 R141
#define PE_CALL_CAST(t, f) ((t) f (0))                  //@ R055 R141
#define PE_SIZE(x)         (sizeof x)                   //@ R055 R141
#define PE_PRODUCT(a, b)   (a * (b))                    //@ R055 R141
#define PE_AFTER_CALL(f, x) (f(0) + x)                  //@ R055 R141

/* An identifier beside a parameter that is an operator once expanded: <iso646.h>'s
   names and a project's own. `not x` and `a PE_PLUS b` look like a type and a
   name, and expand to `! x` and `a + b`. The exception for two adjacent
   identifiers ended at none of them on 2026-10-16, which the review of the change
   found; PE_NEGATED names an operator macro defined only after it, and is reported
   once an expansion shows what the name has become. */
#define PE_NOT(x)          not x                        //@ R055 R141
#define PE_BOTH(a, b)      a and b                      //@ R055 R141
#define PE_COMPL(x)        compl x                      //@ R055 R141
#define PE_PLUS            +                            //@ R055
#define PE_ADD(a, b)       a PE_PLUS b                  //@ R055 R141
#define PE_NEGATED(x)      PE_MINUS x                   //@ R141
#define PE_MINUS           -

static int32_t expression_edges(int32_t value);
static int32_t expression_edges(int32_t value)
{
    return PE_NEGATED(value);
}
