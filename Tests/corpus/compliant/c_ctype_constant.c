/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ctype_constant.c
* Description: Compliant case for MISRA C:2025 Rule 21.13 (R160).
********************************************************************************
*/

/* R160 (21.13) compliant: a stated value inside the range of an unsigned char, or equal to
   the end-of-file value, is what these functions accept, whatever type it was written in. A
   const character holding a letter and a signed byte holding a digit's code were reported
   until 2026-10-16 because of their types; their values are the answer, and they are in
   range.

   Rule 10.3 has its own say where a character meets the int parameter, so R098 rides along
   on those lines. */

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>

static int32_t classify_in_range(void);
static int32_t classify_in_range(void)
{
    const char    letter = 'q';
    const int8_t  digit  = 55;
    int32_t       count  = 0;

    count += isalpha(letter);               //@ R098
    count += isdigit(digit);
    count += isupper((int8_t)65);
    count += isprint(255);
    count += isspace(0);
    count += islower(EOF);
    count += isgraph(-1);

    return count;
}
