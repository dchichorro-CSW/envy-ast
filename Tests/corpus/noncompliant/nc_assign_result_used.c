/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_assign_result_used.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.4 (R119).
********************************************************************************
*/

/* R119 non-compliant: the value an assignment produces is used by the expression
   around it. Each of these is one of the shapes the rule names — an assignment
   used as a condition (which reads as a comparison), an assignment used as a
   subscript, and a chain, whose inner assignments are the ones whose values are
   used.

   The subscript case carries R117 as well, and the standard's own 'See also' points
   there: 'b' is modified in the left subscript and read in the right, and that read
   is no part of what gets stored into it. */

#include "nc_assign_result_used.h"

static int settle(int *a, int start, int step);   //@ R207 R207 R207 R207
static int settle(int *a, int start, int step)   //@ R207 R207 R207 R207
{
    int b = start;   //@ R207
    int c = step;   //@ R207
    int x;   //@ R207
    int y = 0;   //@ R207
    int z;   //@ R207

    if ((x = fetch()) != 0)   //@ R119
    {
        y = x;
    }

    a[b += c] = a[b];   //@ R117 R119

    x = y = z = 0;   //@ R119 R119

    return x + y + z + a[0];
}
