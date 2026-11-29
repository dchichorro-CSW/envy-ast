/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_shift_standard_type.c
* Description: Non-compliant C case: essential type shift standard type.
********************************************************************************
*/

/* Appendix D.7.4, the category half, the other direction: a shift whose left operand is
   not essentially unsigned yields a signed int, so storing the result back in a
   character, a Boolean or an enumeration object changes its category -- Rule 10.3 --
   though the operand had that category. Each operand is Rule 10.1's as well. */
#include <stdbool.h>
#include <stdint.h>

enum colour
{
    RED,
    GREEN
};

static char shifted(char letter, bool flag, enum colour hue);
static char shifted(char letter, bool flag, enum colour hue)
{
    char        as_char = letter << 1;              //@ R098 R096
    bool        as_bool = flag << 1;                //@ R098 R096
    enum colour as_enum = hue << 1;                 //@ R098 R096

    return (as_bool && (as_enum == GREEN)) ? as_char : letter;
}

static char use(void);
static char use(void)
{
    return shifted('a', true, GREEN);
}
