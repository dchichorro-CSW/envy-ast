/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_multichar_constant.c
* Description: Compliant C case: essential type multichar constant.
********************************************************************************
*/

/* Appendix D.6.3: a character constant holding more than one character has its
   standard type, int, as its essential type -- not char -- in both halves of the model.
   Stored in an int32_t it is an essentially signed value of the same width (Rule 10.3 is
   silent), and shifted it is a thirty-two-bit quantity rather than eight bits shifted
   out (Rule 12.2 is silent). A shift of a signed operand is still Rule 10.1's, which
   reports it whatever the width. */
#include <stdint.h>

static int32_t tags(void);
static int32_t tags(void)
{
    int32_t pair    = 'ab';
    int32_t wide    = 'abcd';
    int32_t shifted = 'ab' << 8;                    //@ R096
    int32_t high    = 'abcd' >> 16;                 //@ R096

    return pair + wide + shifted + high;
}
