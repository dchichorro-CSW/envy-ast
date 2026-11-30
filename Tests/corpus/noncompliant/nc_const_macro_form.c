/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_const_macro_form.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.5 (R080).
********************************************************************************
*/

/* R080 non-compliant: the argument of an integer constant macro must be a single
   unsuffixed integer literal whose value fits the exact-width type the macro names.
   The behaviour is undefined otherwise, which is why the rule is Mandatory.

   A minus sign is not part of the argument — negate the macro, not its argument.

   Note what is NOT here. The standard's other two examples, a suffixed argument
   (UINT32_C(10UL)) and a floating one (UINT32_C(10.0)), are hard compile errors on
   this toolchain: the UCRT defines UINT32_C(x) as (x ## U), so they paste into
   '10ULU' and '10.0U', neither of which is a valid literal. The detector reports
   them — the preprocessor callback runs before the error is diagnosed — but a
   fixture must be valid C, so they cannot be locked in here. */
#include <stdint.h>

static int32_t negated_argument(void);
static int32_t negated_argument(void)
{
    /* '-2' is an expression, not a literal: two tokens reach the macro. */
    return INT32_C(-2);   //@ R080
}

static uint32_t computed_argument(void);
static uint32_t computed_argument(void)
{
    /* The macro pastes 'U' onto the last token only, so this becomes '(1 + 1U)' —
       a mixed-category expression, which the essential type model objects to from
       its own direction. That is inherent to giving the macro an expression. */
    return UINT32_C(1 + 1);   //@ R080 R099
}

static uint32_t out_of_range(void);
static uint32_t out_of_range(void)
{
    /* 0x10000 does not fit 16 bits, whatever width uint_least16_t happens to be.
       The macro is also a small variant, which Rule 7.6 objects to separately. */
    return UINT16_C(0x10000);   //@ R080 R081
}
