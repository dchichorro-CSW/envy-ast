/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_undelimited_param.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: macro parameters whose expansion forms an expression, left
   with an operator beside them. An argument arrives as a token sequence rather than
   a value, so the operator binds into the middle of whatever was passed.

   The first is the standard's own example: M1(1 + 2, 3 + 4) expands to
   ( 1 + 2 * 3 + 4 ), which is 11 where 21 was meant.

   LABELLED is here rather than among the compliant fixtures for a reason worth
   keeping: it is compliant with *this* rule -- the first x is an operand of ##, which
   pastes text and forms no expression, and the second is parenthesised -- while the
   ## itself is Rule 20.10's defect. Rule 20.12 is NOT expected either, and that is
   worth stating: the macro is never invoked, and 20.12's condition is about the
   argument a caller supplies. nc_pp_param_mixed_use.c holds the case where one is.
   No R141 is expected on it, and that is what this fixture pins down. */

#define M1(x, y)     ( x * y )        //@ R141 R055
#define SHIFTED(v)   v << 2           //@ R141 R055
#define NEGATE(a)    -a               //@ R141 R055

#define LABELLED(x)  a ## x = ( x )   //@ R055 R144

static int use(int p);                      //@ R207 R207
static int use(int p)                       //@ R207 R207
{
    return p;
}
