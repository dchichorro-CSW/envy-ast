/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compound_literal_braces.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.2 (R090).
********************************************************************************
*/

/* R090 (Rule 9.2) non-compliant: compound literals whose sub-objects are given their
   values without braces -- an array of structures, an array of arrays, and a structure
   holding a structure. Rule 9.2 is asked of a compound literal's list since 2026-10-17,
   the user's decision. */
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

static uint32_t unbraced(uint32_t i);
static uint32_t unbraced(uint32_t i)
{
    const struct pair *pairs = (const struct pair[ 2 ]){ 1U, 2U, 3U, 4U };       //@ R090
    const uint32_t (*grid)[ 2 ] = (const uint32_t[ 2 ][ 2 ]){ 1U, 2U, 3U, 4U };  //@ R090
    const struct outer nested = (struct outer){ 1U, 2U, 3U };                   //@ R090

    return pairs[ i % 2U ].first + grid[ 1 ][ 0 ] + nested.tail;
}
