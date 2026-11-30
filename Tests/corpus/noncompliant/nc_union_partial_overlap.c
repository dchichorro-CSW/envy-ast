/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_partial_overlap.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 (19.1) non-compliant: assignments between members of one union that overlap and
   are not the exact overlap of compatible types the exception allows. int32_t and long
   have one size on this target and are still incompatible types; a 16-bit element over
   the first half of a 32-bit member overlaps it partly, and so does a single byte; and
   where an element index is not a constant, which bytes it occupies cannot be told. */
#include <stdint.h>

union cell                                   //@ R133
{
    int32_t whole;
    long    wide;                            //@ R207
    int16_t halves[4];
    int16_t other_halves[4];
    int8_t  bytes[8];
};

static int32_t partial_overlaps(int32_t index);
static int32_t partial_overlaps(int32_t index)
{
    union cell c = { 0 };

    c.whole = c.wide;                        //@ R132
    c.whole = c.halves[0];                   //@ R132
    c.halves[index] = c.other_halves[0];     //@ R132
    c.bytes[0] = (int8_t)c.whole;            //@ R132

    return (int32_t)c.bytes[0];
}
