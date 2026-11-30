/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_emergent_features.c
* Description: Compliant case for MISRA C:2025 Rule 1.4 (R049).
********************************************************************************
*/

/* R049 (1.4) compliant: nothing asks for the bounds-checking interfaces and nothing uses
   one.

   Note what this fixture deliberately does *not* contain. Rule 1.4 permits one mention of
   the annex — '#define __STDC_WANT_LIB_EXT1__ 0', which switches the interfaces off — but
   Rule 20.15 forbids defining a reserved name and grants no exception for it, so that form
   is reported and needs a deviation. Not mentioning the macro at all satisfies both rules,
   and is what this fixture does. */

#include <string.h>

static void copy_a_name(char* out, const char* in);
static void copy_a_name(char* out, const char* in)
{
    (void)strcpy(out, in);
}

static void copy_some_bytes(void* out, const void* in, size_t count);
static void copy_some_bytes(void* out, const void* in, size_t count)
{
    (void)memcpy(out, in, count);
}

/* A project function whose name happens to end the same way is not the annex's. */
static int checksum_s(const char* text);    //@ R207
static int checksum_s(const char* text)     //@ R207
{
    return (text != NULL) ? (int)strlen(text) : 0;
}

static int use_the_project_function(const char* text); //@ R207
static int use_the_project_function(const char* text) //@ R207
{
    return checksum_s(text);
}
