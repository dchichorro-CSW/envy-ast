/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_character_ordinal.c
* Description: Compliant C case: character ordinal.
********************************************************************************
*/

/* Chapter 10 — "convert a character to its ordinal", which is MISRA's own compliant
   example for Rule 10.2 and was producing findings across four rules until 2026-09-17.

   `cha - '0'` is the one permitted additive form whose result is NOT a character: the
   difference between two characters is how far apart they are, which is a number.
   `s32a = cha - '0'` converts a character to its ordinal and is compliant, while the
   three non-compliant forms beside it return the standard type.

   The model called every additive form involving a character a character, because
   `combine` is handed two categories and no operator. So the ordinal became a character
   and then poisoned everything it flowed into: multiplying it was Rule 10.1, adding to
   it was Rule 10.2, storing it in an int was Rule 10.3, comparing it was Rule 10.4.
   Around a hundred findings across Lua, SQLite and musl, every one of them wrong.

   **Category and width are separate questions and both have to be answered.** Correcting
   the category alone left the width at eight bits, which made `int64_t d = *s - '0'`
   look like a composite widened on assignment and moved the error into Rule 10.6
   instead. The width is the type the usual arithmetic conversions produce — at least
   int, and wider where an operand already is. That lesson was paid for once with
   bit-fields and again here.

   nc_character_arithmetic.c holds the forms that are still findings. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

void ordinals(const char* text, int32_t offset);     //@ R088
void ordinals(const char* text, int32_t offset)
{
    /* The ordinal itself: character minus character is a number. */
    int32_t digit = text[0] - '0';

    /* And, being a number, it takes part in ordinary arithmetic without any of
       chapter 10 having something to say about it. */
    int32_t scaled = (text[1] - '0') * 10;
    int32_t summed = (text[2] - '0') + offset;
    int32_t equal  = ((text[3] - '0') == offset) ? 1 : 0;

    /* The permitted character-producing form, with an offset narrow enough not to
       widen the value: still a character, and still compliant. */
    uint8_t small   = 3U;
    char    shifted = (char) ('0' + small);

    sink(digit + scaled + summed + equal + (int32_t) shifted);
}
