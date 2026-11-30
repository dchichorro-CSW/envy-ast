/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_side_effect.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.6 (R121).
********************************************************************************
*/

/* R121 non-compliant: the operand of sizeof holds a side effect. The operand is
   not evaluated, so the increment never happens and the call is never made — the
   code says one thing and does another.

   Each case is written as a return so that the sizeof result is not also assigned:
   that would add a second side effect to the expression and bring R118 in too. */

#include "nc_sizeof_side_effect.h"

static unsigned long long measure_increment(int j);   //@ R207 R207
static unsigned long long measure_increment(int j)   //@ R207 R207
{
    int k = j;   //@ R207

    return sizeof(k++);   //@ R121
}

static unsigned long long measure_subscript(const int *a, int i);   //@ R207 R207 R207
static unsigned long long measure_subscript(const int *a, int i)   //@ R207 R207 R207
{
    int n = i;   //@ R207

    return sizeof(a[n++]);   //@ R121
}

static unsigned long long measure_call(void);   //@ R207
static unsigned long long measure_call(void)   //@ R207
{
    return sizeof(width());   //@ R121
}

static unsigned long long measure_assignment(int *p, int j);   //@ R207 R207 R207
static unsigned long long measure_assignment(int *p, int j)   //@ R207 R207 R207
{
    /* The assignment's value is what sizeof takes its type from, so 13.4 has a
       word to say about this one as well. */
    return sizeof(*p = j);   //@ R119 R121
}
