/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case nc_interface_mismatch.
********************************************************************************
*/

/* R083: the definition disagrees with the header on parameter names -- and worse,
   it swaps them, so a reader matching them up by name matches the wrong ones. This
   is the standard's own example. */
#include "api.h"

int limit = 10;   //@ R207

int divide(int den, int num)   //@ R083 R207 R207 R207
{
    return num / den;
}

/* A qualifier written in the header and not here. The parameter types are compatible
   as far as the language is concerned -- a top-level qualifier does not change a
   function's type -- which is exactly why the rule has to ask. */
void clamp(int *value)   //@ R083 R207
{
    if (*value > limit)
    {
        *value = limit;
    }
}
