/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ctype_argument.c
* Description: Compliant case for MISRA C:2025 Rule 21.13 (R160).
********************************************************************************
*/

/* R160 compliant: every value handed to a character classification or conversion
   function is converted to unsigned char first, which is what makes it representable
   whatever the byte holds. An int that already carries such a value, or EOF, is
   equally fine. */
#include <ctype.h>
#include <stdio.h>

static int count_letters(const char* text); //@ R207
static int count_letters(const char* text)  //@ R207
{
    int total = 0;                          //@ R207
    int index = 0;                          //@ R207
    int wide  = 0;                          //@ R207

    for (index = 0; text[index] != '\0'; index++)
    {
        /* The cast the rule is asking for, and then the one Rule 10.3 asks for. MISRA
           spells both in its own example for Rule 21.13 and says why in a note beside
           it: the int casts there are required to comply with Rule 10.3, because these
           functions declare an int parameter and passing a character or an unsigned
           value to it changes essential type category. */
        if (isalpha((int)(unsigned char)text[index]) != 0)
        {
            total++;
        }
    }

    /* An int holding either a byte value or EOF is what the functions are for. */
    wide = EOF;

    if (isspace(wide) != 0)
    {
        total++;
    }

    return total;
}
