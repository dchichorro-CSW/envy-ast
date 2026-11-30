/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_library_pointer_const.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.19 (R166).
********************************************************************************
*/

/* R166 non-compliant: a pointer the library hands back, held somewhere it can be
   written through. These functions return an address into the implementation's own
   storage, and modifying what it addresses is undefined.

   R086 lands on the same three objects, and the two rules agree: nothing here writes
   through them, so Rule 8.13 asks for the const qualifier that Rule 21.19 requires.
   21.19 is the stronger claim — it is Mandatory, and holds whatever the program does
   with the pointer afterwards. */
#include <locale.h>
#include <string.h>

static int describe(int code);              //@ R207 R207
static int describe(int code)               //@ R207 R207
{
    char*         message = strerror(code); //@ R166 R086
    char*         locale  = NULL; //@ R086
    struct lconv* numbers = NULL; //@ R086
    int           total   = 0;              //@ R207

    locale = setlocale(LC_ALL, NULL); //@ R166

    numbers = localeconv(); //@ R166

    total = (message != NULL) ? 1 : 0;
    total = total + ((locale != NULL) ? 1 : 0);
    total = total + ((numbers != NULL) ? 1 : 0);

    return total;
}
