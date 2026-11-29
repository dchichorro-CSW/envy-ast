/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_returns_c99.c
* Description: Compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

//@std c99
/* R022 compliant (Rule 17.9): Rule 17.9 applies to C11 alone. A C99 function marked with the
   compiler's own noreturn attribute is outside it, although it can return. */
#include <stdint.h>
#include <stdlib.h>

static void fail(int32_t code) __attribute__((noreturn));
static void fail(int32_t code)
{
    if (code > 0)
    {
        abort();                     //@ R155
    }
}
