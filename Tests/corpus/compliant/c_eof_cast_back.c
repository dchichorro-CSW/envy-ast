/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_eof_cast_back.c
* Description: Compliant case for MISRA C:2025 Rule 22.7 (R180).
********************************************************************************
*/

/* R180 (22.7) compliant: a cast to int over a value that already was the int the library
   returned changes nothing, and is passed whether it is written here or by a macro of the
   project's. A conversion spelled inside a standard header's own macro is the library's
   way of building its result, and is left as it stands.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this file
   is compliant with 22.7, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>
#include "c_eof_system_macro.h"

#define AS_INT(x) ((int32_t)(x))

static int32_t cast_over_the_return(void);
static int32_t cast_over_the_return(void)
{
    return ((int32_t)getchar() == EOF) ? 1 : 0; //@ R153
}

static int32_t cast_over_an_int(void);
static int32_t cast_over_an_int(void)
{
    const int32_t value = getchar();        //@ R153

    return (EOF != (int32_t)value) ? 1 : 0;
}

static int32_t cast_over_an_assignment(void);
static int32_t cast_over_an_assignment(void)
{
    int32_t c = 0;

    return ((int32_t)(c = fgetc(stdin)) == EOF) ? 1 : 0; //@ R153 R119
}

static int32_t cast_by_a_macro_over_an_int(void);
static int32_t cast_by_a_macro_over_an_int(void)
{
    const int32_t value = getchar();        //@ R153

    return (AS_INT(value) == EOF) ? 1 : 0;
}

static int32_t the_library_macro(void);
static int32_t the_library_macro(void)
{
    return (VENDOR_GETC() == EOF) ? 1 : 0;
}
