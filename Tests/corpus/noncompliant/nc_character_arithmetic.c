/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_character_arithmetic.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.2 (R097).
********************************************************************************
*/

/* R097 (Rule 10.2) — the additive forms character data may NOT take part in, and what
   they are worth once the rule has spoken.

   All three of these return the standard type, which
   is the half the model used to get wrong: it called every additive form involving a
   character a character, so a non-compliant form went on being treated as character data
   everywhere downstream. c_character_ordinal.c holds the compliant side, and the
   `cha - '0'` line there is the one that matters — the difference between two characters
   is a number, and it is the shape every "convert a digit to its value" in real code is
   made of.

   The permitted forms are: a character plus an integer either way round, a character
   minus an integer, and a character minus a character. Nothing else. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

void bad_character_arithmetic(char letter, int16_t count, float f); //@ R088
void bad_character_arithmetic(char letter, int16_t count, float f)
{
    /* An integer reduced BY a character: the character is not the value being
       reduced, which is what the rule permits. */
    int16_t ordinal = (int16_t) (count - 'a');          //@ R097

    /* Two characters added: adding one encoding to another means nothing. */
    char joined = (char) (letter + ':');                //@ R097 R103

    /* A character and a floating value. */
    char scaled = (char) ('0' + f);                     //@ R097 R103

    sink((int32_t) ordinal + (int32_t) joined + (int32_t) scaled);
}
