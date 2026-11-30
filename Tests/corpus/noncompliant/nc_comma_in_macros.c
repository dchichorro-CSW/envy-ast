/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comma_in_macros.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.3 (R045).
********************************************************************************
*/

/* R045 (12.3) non-compliant: comma operators the project wrote inside macros. The rule
   has no exception for a macro, and only the contents of the standard headers are
   outside the guidelines; until 2026-10-16 every comma reached through any macro was
   passed over. A comma in a project macro's body is reported once, at the definition,
   however often the macro is expanded; one written in a macro's argument is reported
   where it is written. */
#include <assert.h>
#include <stdint.h>

#define SEQUENCE(a, b) ( ( a ), ( b ) )             //@ R045
#define SEPARATOR ,                                 //@ R045
#define IDENTITY(x) ( x )

static int32_t sequences(int32_t first, int32_t second);
static int32_t sequences(int32_t first, int32_t second)
{
    int32_t r = SEQUENCE(first, second);

    r = SEQUENCE(r, first);
    r = IDENTITY((first, r));                       //@ R045
    r = (second SEPARATOR r);
    assert((r > 0, first > 0));                     //@ R045

    return r;
}
