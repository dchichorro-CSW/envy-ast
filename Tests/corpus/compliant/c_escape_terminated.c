/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escape_terminated.c
* Description: Compliant case for MISRA C:2025 Rule 4.1 (R061).
********************************************************************************
*/

/* R061 compliant: every octal and hexadecimal escape is terminated, either by the
   end of its own literal or by the start of another escape.

   Adjacent string literal tokens are separate literals for this rule, which is what
   makes the first form work: the escape ends where its token does. Escapes that are
   not numeric — '\n', '\t', '\' — are outside the rule, since they consume a fixed
   single character and cannot run on. */

#include "c_escape_terminated.h"

static void emit(void);
static void emit(void)
{
    const char *split  = "\x4B" "e";
    const char *joined = "\x4B\x65";
    const char *plain  = "plain text\n";
    const char *octal  = "\113";

    take(split);
    take(joined);
    take(plain);
    take(octal);
    take_char((char)'\141\t');
    take_char('\n');
}
