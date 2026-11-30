/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_consistent.c
* Description: Compliant C case: essential type consistent.
********************************************************************************
*/

/* Chapter 10 compliant: every operand's essential type suits its operator, both
   operands of each arithmetic operator share a category, nothing is assigned across
   categories or widths, and no cast expresses a conversion the model rejects. The
   model's own boundaries are exercised too — a pointer expression is outside it
   altogether, adding an offset to character data is the arithmetic Rule 10.2 permits,
   and a constant cast to a Boolean type is the form Rule 10.3's own example uses. */
#include <stddef.h>

static unsigned int combine(unsigned int bits, int count, double scale, char letter, _Bool flag, const int* cursor); //@ R207 R207 R207 R207
static unsigned int combine(unsigned int bits, int count, double scale, char letter, _Bool flag, //@ R207 R207 R207
                     const int* cursor)     //@ R207
{
    unsigned int total   = 0U;              //@ R207
    int          sum     = 0;               //@ R207
    double       scaled  = 0.0;
    char         shifted = '\0';
    _Bool        state   = (_Bool)0;

    total = bits + 1U;

    sum = count + 1;

    scaled = scale + 1.0;

    shifted = letter + 1;

    state = flag && (count > 0);

    state = !flag;

    state = cursor != NULL;

    return total;
}
