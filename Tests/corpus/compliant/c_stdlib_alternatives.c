/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_alternatives.c
* Description: Compliant case for MISRA C:2025 Rule 21.7 (R154).
********************************************************************************
*/

/* R154 compliant: the conversion functions that report failure through an end pointer
   are the replacement Rule 21.7 asks for, and other library functions are not touched
   by these rules.

   They report failure through errno as well, so they carry the discipline Rules 22.8
   and 22.9 ask for: errno cleared before the call, tested after it. Without that this
   file would be a compliant example of one rule and a breach of two others. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>

static long parse_number(const char* text, char** end, int* failed); //@ R207 R207
static long parse_number(const char* text, char** end, int* failed) //@ R207 R207
{
    long value;                             //@ R207

    errno = 0;

    value = strtol(text, end, 10);

    if (errno != 0)
    {
        *failed = 1;
        value   = 0;
    }

    return value;
}

static double parse_real(const char* text, char** end, int* failed); //@ R207
static double parse_real(const char* text, char** end, int* failed) //@ R207
{
    double value;

    errno = 0;

    value = strtod(text, end);

    if (errno != 0)
    {
        *failed = 1;
        value   = 0.0;
    }

    return value;
}

static size_t text_length(const char* text);
static size_t text_length(const char* text)
{
    return strlen(text);
}
