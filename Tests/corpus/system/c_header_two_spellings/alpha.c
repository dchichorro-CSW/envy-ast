/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case c_header_two_spellings.
********************************************************************************
*/

/* R041 compliant, and a permanent guard against a false positive.

   Rule 8.5 asks whether an external identifier is declared in more than one FILE.
   Both files here reach the same header, but spell the path differently: one
   "sub/shared.h", the other "sub/../sub/shared.h". A presumed source location
   carries the path as written, so comparing spellings makes one header look like
   two and reports a program that is entirely correct.

   The real project this came from is worse: a vendor gpio.h is included four ways
   -- <gpio.h>, <GPIO/gpio.h>, <GPIO\gpio.h> and "gpio.h" -- because both its
   directory and the one above it are on the include path. Neither file may
   produce a finding. */
#include "sub/shared.h"

int alpha_use(void);   //@ R088 R207

int alpha_use(void)   //@ R207
{
    return shared_get(1);
}
