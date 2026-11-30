/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_bound_local_ok.c
* Description: Compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/*
 * R122 compliant — MISRA C:2025 Rule 18.1. Each index below is a local that does not
 * certainly hold its initial value where it is used -- it is assigned, incremented,
 * has its address taken, is volatile, or is read by the condition that guards the
 * subscript -- or one whose constant is inside the bound, so no subscript leaves its
 * array.
 */
#include <stdint.h>

static void adjust(int32_t *value);
static int32_t read_inside(void);
static int32_t read_inside(void)
{
    int32_t          values[ 10 ] = { 0 };
    int32_t          assigned     = 12;
    int32_t          stepped      = 12;
    int32_t          addressed    = 12;
    volatile int32_t changing     = 12;
    int32_t          tested       = 12;
    int32_t          inside       = 9;
    int32_t          result       = 0;

    assigned = 3;
    ++stepped;
    adjust(&addressed);

    result = values[ assigned ] + values[ stepped ] + values[ addressed ] +
             values[ changing ] + values[ inside ];

    if (tested < 10)
    {
        result += values[ tested ];
    }

    return result;
}
