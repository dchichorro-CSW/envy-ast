/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadowed_tag.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) non-compliant: a structure, union or enumeration declared in a block under
   a tag already visible from an outer scope. The inner declaration is a new type, and
   inside the block the tag names it rather than the outer one -- which MISRA counts
   against this rule as well as against Rule 5.7, whose whole-program half the corpus
   reaches only through a group. A tag declared inside a structure has the structure's
   scope in C. The unions are Rule 19.2's (R133). */
#include <stdint.h>

struct reading
{
    uint16_t raw;
    struct calibration
    {
        uint16_t offset;
    } cal;
};

union word   //@ R133
{
    uint16_t half;
    uint32_t full;
};

static uint32_t local_types(void);
static uint32_t local_types(void)
{
    struct reading                                     //@ R065
    {
        uint32_t wide;
    } r = { 1U };
    union word                                         //@ R065 R133
    {
        uint8_t byte;
    } w = { 2U };
    struct calibration                                 //@ R065
    {
        uint32_t gain;
    } c = { 3U };

    return r.wide + (uint32_t)w.byte + c.gain;
}
