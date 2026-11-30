/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_array_bound_local.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/*
 * R122 non-compliant — MISRA C:2025 Rule 18.1 with an index or an offset held in a
 * local that is initialized with a constant and only ever read, never written or
 * tested: it holds the constant wherever it is used, so the subscript or the
 * arithmetic leaves the array as surely as a constant written out would -- past the
 * end, before the start, and by '+' beyond one past the end.
 *
 * Only a constant written as one was read until 2026-10-17. MISRA C++ Rule 8.7.1 asks
 * the same through the twin.
 */
#include <stdint.h>

static int32_t read_outside(void);
static int32_t read_outside(void)
{
    int32_t        values[ 10 ] = { 0 };
    int32_t        past         = 10;
    int32_t        before       = -1;
    int32_t        beyond       = 11;
    const int32_t *end          = values + beyond;          //@ R122 R125

    return values[ past ] + values[ before ] + *( end - 1 ); //@ R122 R122 R125
}
