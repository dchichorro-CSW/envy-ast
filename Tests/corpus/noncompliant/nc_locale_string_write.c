/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_locale_string_write.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.19 (R166).
********************************************************************************
*/

/* R166 (21.19) non-compliant: a write into characters the library owns -- through a
   character pointer of the locale structure localeconv returned, even from a pointer to a
   const structure, or through the string getenv or strerror returned. Assignment, compound
   assignment, increment, a library function's destination, and a copy of such a pointer into
   one that can write through it are all writes. Until 2026-10-16 only the stored result of
   the four functions was checked, so none of these was reported.

   R086 (8.13), R097 (10.2) and R098 (10.3) have their own say on some of these lines. */

#include <locale.h>
#include <stdlib.h>
#include <string.h>

static void write_through_the_grouping(void);
static void write_through_the_grouping(void)
{
    const struct lconv* numbers = localeconv();

    numbers->grouping[1] = '\3';                //@ R166
}

static void write_through_the_point(void);
static void write_through_the_point(void)
{
    const struct lconv* numbers = localeconv();

    *numbers->decimal_point = ',';              //@ R166
    numbers->thousands_sep[0]++;                //@ R166
    numbers->mon_grouping[0] += '\1';           //@ R166 R097 R098
}

static void write_through_the_call(void);
static void write_through_the_call(void)
{
    localeconv()->positive_sign[0] = '+';       //@ R166
}

static void copied_into_a_writable_pointer(void);
static void copied_into_a_writable_pointer(void)
{
    const struct lconv* numbers = localeconv();
    char*               sign    = numbers->negative_sign; //@ R166 R086

    (void)sign;
}

static void filled_by_the_library(void);
static void filled_by_the_library(void)
{
    const struct lconv* numbers = localeconv();

    (void)strcpy(numbers->currency_symbol, "EUR"); //@ R166
}

static void written_into_the_environment(void);
static void written_into_the_environment(void)
{
    getenv("HOME")[0] = '/';                    //@ R166
    *strerror(0) = 'E';                         //@ R166
}
