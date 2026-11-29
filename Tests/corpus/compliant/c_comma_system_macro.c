/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_comma_system_macro.c
* Description: Compliant case for MISRA C:2025 Rule 12.3 (R045).
********************************************************************************
*/

/* R045 (12.3) compliant: commas that are not the comma operator, and a comma operator the
   standard library's own macro supplies. Only a comma SPELLED in a system header is
   excused -- what the project writes, in its own macro or in a macro's argument, is
   still reported (nc_comma_in_macros.c). */
#include <assert.h>
#include <stdint.h>

#define PAIR(a, b) ( ( a ) + ( b ) )

static int32_t combine(int32_t first, int32_t second);
static int32_t combine(int32_t first, int32_t second)
{
    int32_t sum = 0, product = 1;

    assert(first > 0);
    sum     = PAIR(first, second);
    product = product * first;

    return sum + product;
}
