/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_compound_literal_zero.c
* Description: Compliant case for MISRA C:2025 Rules 9.2 and 9.3 (R090, R091).
********************************************************************************
*/

/* R090 (Rule 9.2) and R091 (Rule 9.3) compliant: the '{ 0 }' fill, which both rules
   allow of a compound literal as of a declaration -- an array, a structure, an array of
   structures -- and an array literal given only designated elements, Rule 9.3's
   sparse-array exception. */
#include <stdint.h>

struct pair
{
    uint32_t first;
    uint32_t second;
};

static uint32_t zeroed(uint32_t i);
static uint32_t zeroed(uint32_t i)
{
    const uint32_t    *table  = (const uint32_t[ 4 ]){ 0 };
    const struct pair  single = (struct pair){ 0 };
    const struct pair *pairs  = (const struct pair[ 2 ]){ 0 };
    const uint32_t    *sparse = (const uint32_t[ 8 ]){ [ 2 ] = 1U, [ 5 ] = 2U };

    return table[ i % 4U ] + single.first + pairs[ 1 ].second + sparse[ 2 ];
}
