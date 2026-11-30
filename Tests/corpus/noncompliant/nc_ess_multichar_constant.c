/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_multichar_constant.c
* Description: Non-compliant C case: essential type multichar constant.
********************************************************************************
*/

/* Appendix D.6.3, the other direction: a multi-character constant is essentially signed
   int, so storing one in a char narrows a signed value into a character, and storing one
   in a floating or a narrower signed object is the category or the width changing --
   Rule 10.3 each time -- where a single-character constant into a char is the ordinary
   case. (Into an unsigned object it is not reported: a non-negative constant that fits
   is the rule's exception.) Its width is int's, so a shift by that width or more is
   beyond it (Rule 12.2), while a single character is eight bits and a shift by eight
   already is. */
#include <stdint.h>

static int32_t letters(void);
static int32_t letters(void)
{
    char     single = 'a';
    char     pair   = 'ab';                         //@ R098
    float    real   = 'ab';                         //@ R098
    int8_t   small  = 'ab';                         //@ R098
    int32_t  past   = 'ab' << 32;                   //@ R044 R096
    int32_t  one    = 'a' << 8;                     //@ R044 R096

    return ((( char )( single + 1 ) == pair) ? 1 : 0) + ( int32_t ) real + small + past + one;
}
