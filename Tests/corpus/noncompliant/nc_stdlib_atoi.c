/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_atoi.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.7 (R154).
********************************************************************************
*/

/* R154 non-compliant: uses the string-to-number conversions that report no error,
   which Rule 21.7 forbids. */
#include <stdlib.h>

static int parse_all(const char* text);     //@ R207
static int parse_all(const char* text)      //@ R207
{
    int       n = atoi(text);    //@ R154 R207
    long      l = atol(text);    //@ R154 R207
    long long q = atoll(text);   //@ R154 R207
    double    d = atof(text);    //@ R154

    return n + (int)l + (int)q + (int)d;
}
