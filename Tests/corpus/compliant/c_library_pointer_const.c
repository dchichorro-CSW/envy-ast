/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_library_pointer_const.c
* Description: Compliant case for MISRA C:2025 Rule 21.19 (R166).
********************************************************************************
*/

/* R166 compliant: every pointer the library hands back is held in a pointer to a
   const-qualified type, so nothing in the program can write through it. */
#include <locale.h>
#include <string.h>

static int describe(int code);              //@ R207 R207
static int describe(int code)               //@ R207 R207
{
    const char*         message = strerror(code);
    const char*         locale  = NULL;
    const struct lconv* numbers = NULL;
    int                 total   = 0;        //@ R207

    locale = setlocale(LC_ALL, NULL);

    numbers = localeconv();

    total = (message != NULL) ? 1 : 0;
    total = total + ((locale != NULL) ? 1 : 0);
    total = total + ((numbers != NULL) ? 1 : 0);

    return total;
}
