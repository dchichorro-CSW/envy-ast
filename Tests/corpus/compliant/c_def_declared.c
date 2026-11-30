/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_def_declared.c
* Description: Compliant case for MISRA C:2025 Rule 8.4 (R042).
********************************************************************************
*/

/* R042 compliant: every external definition has a declaration before it, which is
   what obliges the compiler to check the two against each other. In real code the
   declaration comes from a header the defining file includes; written out here so
   the fixture stays a single translation unit.

   Internal linkage is outside the rule — nothing beyond this file can refer to a
   static entity, so there is no interface to keep in step. */
#include "c_def_declared.h"

int        g_total = 7;   //@ R207

static int scale(int x);   //@ R207 R207
static int scale(int x)   //@ R207 R207
{
    return x * g_total;
}

static int g_hidden = 1;   //@ R207

static int shrink(int x)   //@ R207 R207
{
    return x - g_hidden;
}

static int apply(int x);   //@ R207 R207
static int apply(int x)   //@ R207 R207
{
    return scale(shrink(x));
}
