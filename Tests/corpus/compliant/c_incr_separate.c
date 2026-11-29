/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_incr_separate.c
* Description: Compliant case for MISRA C:2025 Rule 13.3 (R118).
********************************************************************************
*/

/* R118 compliant: MISRA's own suggested rewrite. The non-compliant expression
   'a = ++b + c--' becomes three statements, each carrying one side effect — which
   is also the shape a reader can follow. */

#include "c_incr_separate.h"

static int settle(int seed);   //@ R207 R207
static int settle(int seed)   //@ R207 R207
{
    int a;   //@ R207
    int b = seed;   //@ R207
    int c = seed;   //@ R207
    int r;   //@ R207

    ++b;
    a = b + c;
    c--;

    /* A call alone is one side effect; so is the increment on the next line. */
    r = probe();
    r++;

    return a + c + r;
}
