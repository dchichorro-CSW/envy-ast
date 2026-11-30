/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ext_omitted_middle.c
* Description: Non-compliant case for MISRA C:2025 Dir 1.2 (R202).
********************************************************************************
*/

/* R202 (Dir 1.2) non-compliant: the conditional operator with its middle operand left
   out. 'a ?: b' is a GNU extension -- it yields the first operand when that compares
   unequal to zero, and evaluates it only once -- where the Standard's conditional
   operator always has three operands. The finding is placed on the '?', so the form
   kept behind one macro is one finding at the macro however often it is used. */
#include <stdint.h>

#define OR_DEFAULT( x ) ( ( x ) ?: 7 )            //@ R202

static int32_t pick(int32_t a, const int32_t *p, const int32_t *q);
static int32_t pick(int32_t a, const int32_t *p, const int32_t *q)
{
    const int32_t  value  = a ?: 5;               //@ R202
    const int32_t *chosen = p ?: q;               //@ R202
    const int32_t  gap    = a ? /* empty */ : 6;  //@ R202

    return value + *chosen + gap + OR_DEFAULT( a ) + OR_DEFAULT( value );
}
