/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_essential_enum_boolean.c
* Description: Non-compliant C case: essential enum boolean.
********************************************************************************
*/

//@boolean-type bool_t
/* R096/R098/R099/R100 non-compliant: the constants of a Boolean enumeration used as numbers.
   Told which type is Boolean, the model gives an enumeration that defines it a Boolean
   essential type (Appendix D.6.2), and a Boolean is not a number: stored in a signed object
   it breaches Rule 10.3, cast to one Rule 10.5, and as an operand of '+' Rule 10.1 and, beside
   a signed operand, Rule 10.4. */
#include <stdint.h>

typedef enum
{
    B_FALSE = 0,
    B_TRUE  = 1
} bool_t;

static int32_t numbers(void);
static int32_t numbers(void)
{
    int32_t a = B_TRUE;                  //@ R098
    int32_t b = (int32_t)B_FALSE;        //@ R100
    int32_t c = B_TRUE + 1;              //@ R096 R099

    return a + b + c;
}
