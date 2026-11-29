/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unterminated_array_read.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.17 (R164).
********************************************************************************
*/

/* R164 (21.17) non-compliant: a local character array whose initialiser fills every element
   with a character that is not null, read by a string function to its terminator -- which it
   does not have. Nothing in the function writes the array or lets its address out, so
   nothing can have given it one. strlen, strrchr, strcpy's source and either argument of
   strcat all read on past the end.

   R098 (10.3) rides along where a character constant meets an int parameter. */

#include <stdint.h>
#include <string.h>

static size_t length_of_a_full_array(void);
static size_t length_of_a_full_array(void)
{
    char word[4] = "four";

    return strlen(word);                        //@ R164
}

static const char* last_dot_of_a_full_array(void);
static const char* last_dot_of_a_full_array(void)
{
    const char name[5] = "a.b.c";

    return strrchr(name, (int32_t)'.');         //@ R164
}

static void copied_from_a_full_array(char* destination);
static void copied_from_a_full_array(char* destination)
{
    char code[3] = { 'X', 'Y', 'Z' };

    (void)strcpy(destination, code);            //@ R164
}

static void appended_from_a_full_array(char* destination);
static void appended_from_a_full_array(char* destination)
{
    char tail[2] = "ok";

    (void)strcat(destination, tail);            //@ R164
}

/* An element read changes nothing: the array is still without a terminator. */
static size_t read_then_measured(void);
static size_t read_then_measured(void)
{
    char    word[4] = "abcd";
    size_t  length  = 0U;
    uint8_t first   = (uint8_t)word[0];

    length = strlen(word);                      //@ R164

    return length + first;
}
