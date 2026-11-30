/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ctype_argument.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.13 (R160).
********************************************************************************
*/

/* R160 non-compliant: a signed character handed to a character classification or
   conversion function. Those take an int and are defined only for values that fit an
   unsigned char, or for EOF — so a byte with its high bit set arrives as a negative
   number the function has no answer for. */
#include <ctype.h>

static int count_letters(const char* text); //@ R207
static int count_letters(const char* text)  //@ R207
{
    int   total = 0;                        //@ R207
    int   index = 0;                        //@ R207
    char  c     = '\0';
    signed char raw = 0;                    //@ R207

    for (index = 0; text[index] != '\0'; index++)
    {
        c = text[index];

        /* Rule 10.3 has something to say about each of these as well, and MISRA says
           so itself: the int casts in its own Rule 21.13 example are there, by its own
           note, to comply with Rule 10.3. A char passed to an int parameter changes
           essential type category whatever else is wrong with it. */
        if (isalpha(c) != 0) //@ R098 R160
        {
            total++;
        }

        if (isdigit(text[index]) != 0) //@ R098 R160
        {
            total++;
        }

        raw = (signed char)text[index];

        if (toupper(raw) != 0) //@ R160
        {
            total++;
        }
    }

    return total;
}
