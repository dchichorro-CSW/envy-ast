/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compound_literal_partial.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.3 (R091).
********************************************************************************
*/

/* R091 (Rule 9.3) non-compliant: compound literals whose arrays are given some elements
   and leave the rest to the language's zero rule -- an array literal, an array member of
   a structure literal as musl's lookup_name.c writes an address, and an array of arrays.
   A compound literal is an initializer, and Rule 9.3 is asked of its list since
   2026-10-17, the user's decision. */
#include <stdint.h>

struct address
{
    uint32_t family;
    uint8_t  addr[ 16 ];
};

static uint32_t partial(uint32_t i);
static uint32_t partial(uint32_t i)
{
    const uint32_t       *table = (const uint32_t[ 4 ]){ 1U, 2U };           //@ R091
    const struct address  local = (struct address){ .family = 2U,
                                                    .addr = { 127U, 0U, 0U, 1U } };   //@ R091
    const uint8_t (*rows)[ 2 ] = (const uint8_t[ 2 ][ 2 ]){ { 1U, 2U }, { 3U } };     //@ R091

    return table[ i % 4U ] + local.addr[ 0 ] + rows[ 1 ][ 0 ];
}
