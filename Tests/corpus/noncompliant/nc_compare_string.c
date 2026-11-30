/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compare_string.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.14 (R161).
********************************************************************************
*/

/* R161 non-compliant: a null-terminated string compared with a byte comparison. It
   reads a fixed count rather than stopping at the terminator, so two strings holding
   the same characters still differ if whatever follows the terminator differs.

   Every line carries R161 and R163 together, and necessarily: Rule 21.16 restricts
   what the byte comparison may address at all, and a character type is not on its
   list — which is the same fact this rule reads a different way. */
#include <string.h>

static const char g_key[] = "alpha";

static int matches(const char* candidate);  //@ R207
static int matches(const char* candidate)   //@ R207
{
    int found = 0;                          //@ R207

    /* A string literal is a null-terminated string by definition. */
    if (memcmp(candidate, "alpha", 5U) == 0) //@ R161 R163
    {
        found = 1;
    }

    /* An array of character type that a string literal initialises holds a null
       character just as surely. */
    if (memcmp(candidate, g_key, sizeof(g_key)) == 0) //@ R161 R163
    {
        found = 2;
    }

    if (memcmp("beta", candidate, 4U) == 0) //@ R161 R163
    {
        found = 3;
    }

    return found;
}
