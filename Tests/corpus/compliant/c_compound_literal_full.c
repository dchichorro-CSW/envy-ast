/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_compound_literal_full.c
* Description: Compliant case for MISRA C:2025 Rules 9.2 and 9.3 (R090, R091).
********************************************************************************
*/

/* R090 (Rule 9.2) and R091 (Rule 9.3) compliant: compound literals initialized whole and
   braced -- an array given every element, an array whose size is its list, an array of
   structures with a brace per structure, and a structure holding a structure. */
#include <stdint.h>

struct pair
{
    uint32_t first;
    uint32_t second;
};

struct outer
{
    struct pair inner;
    uint32_t    tail;
};

static uint32_t full(uint32_t i);
static uint32_t full(uint32_t i)
{
    const uint32_t     *table  = (const uint32_t[ 3 ]){ 1U, 2U, 3U };
    const uint32_t     *sized  = (const uint32_t[]){ 4U, 5U };
    const struct pair  *pairs  = (const struct pair[ 2 ]){ { 1U, 2U }, { 3U, 4U } };
    const struct outer  nested = (struct outer){ { 1U, 2U }, 3U };

    return table[ i % 3U ] + sized[ 1 ] + pairs[ 1 ].first + nested.tail;
}
