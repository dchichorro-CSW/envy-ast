/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_precedence_explicit.c
* Description: Compliant case for MISRA C:2025 Rule 12.1 (R114).
********************************************************************************
*/

/* R114 compliant: the groupings the rule leaves alone, and the ones it asks to be
   written out.

   Operators of equal precedence need nothing — the operand ties rather than
   exceeding, so 'a + b + c' and 'a + b - c + d' are all compliant. A primary or a
   postfix operand needs nothing either, being precedence 16 or 15, which is why
   'a[i] + b' and '*p + n' are clean. An expression whose own precedence is outside
   2 to 12 is not examined at all, so an argument list and a plain assignment are
   left alone. And a parenthesised operand is a primary, which is the fix. */

#include <stdint.h>

#include "c_precedence_explicit.h"

static int arrange(int a, int b, int c, int d, const int *p, const int *arr, int i);   //@ R207 R207 R207 R207 R207 R207 R207 R207
static int arrange(int a, int b, int c, int d, const int *p, const int *arr, int i)   //@ R207 R207 R207 R207 R207 R207 R207 R207
{
    int total = 0;   //@ R207

    /* The shift keeps operands of its own. Rule 10.1 gives a bit-pattern operator only
       essentially unsigned ones, and this file is about where the parentheses go. */
    uint32_t bits  = 1U;
    uint32_t place = 2U;

    total += a + b + c;
    total += a + b - c + d;
    total += (a + b) + c;
    total += a + (b + c);

    total += arr[i] + b;
    total += *p + a;

    total += f(a + b, c);
    bits += (bits << (place + 1U));
    total += (a == b) ? a : (a - b);
    total += (a * b) + c;

    return total + (int)bits;
}
