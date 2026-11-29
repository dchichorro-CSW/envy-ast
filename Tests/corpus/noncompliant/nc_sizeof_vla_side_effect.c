/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_vla_side_effect.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.6 (R121).
********************************************************************************
*/

/* R121 non-compliant: sizeof of a variable-length array type. Here the size
   expression IS evaluated, so the same operator behaves one way for an ordinary
   type and another way for this one — which is what makes a side effect in it
   dangerous.

   The type spelled in each operand is a variable-length array type, which Rule 18.8
   bans wherever it is named, so R129 reports each of them too -- until 2026-10-16 it
   asked only declarations, and this note said so. */

#include "nc_sizeof_vla_side_effect.h"

static unsigned long long measure_increment(int n);   //@ R207 R207
static unsigned long long measure_increment(int n)   //@ R207 R207
{
    int k = n;   //@ R207

    return sizeof(int[k++]);   //@ R121 R129
}

static unsigned long long measure_call(void);   //@ R207
static unsigned long long measure_call(void)   //@ R207
{
    return sizeof(int[bound()]);   //@ R121 R129
}

static unsigned long long measure_nested(int n);   //@ R207 R207
static unsigned long long measure_nested(int n)   //@ R207 R207
{
    int k = n;   //@ R207

    /* The side effect is buried in the element type of the outer array. */
    return sizeof(int[4][k++]);   //@ R121 R129
}
