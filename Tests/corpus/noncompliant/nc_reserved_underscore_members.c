/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_reserved_underscore_members.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (Rule 5.10) non-compliant: members whose names begin with an underscore -- of a
   structure, of a union, a bit-field, and a member of a structure declared in a block.
   A member is in its structure's name space and never at file scope, which is why the C
   Standard does not reserve it; MISRA's underscore case has no scope, and the user took
   MISRA's reading on 2026-10-17. The union keyword is Rule 19.2's (R133). */
#include <stdint.h>

struct buffer
{
    uint32_t _length;                       //@ R072
    uint32_t capacity;
};

union word                                  //@ R133
{
    uint32_t _raw;                          //@ R072
    uint8_t  bytes[ 4 ];
};

struct flags
{
    uint32_t _armed : 1;                    //@ R072
    uint32_t ready  : 1;
};

static uint32_t members(const struct buffer *b, const union word *w, const struct flags *f);
static uint32_t members(const struct buffer *b, const union word *w, const struct flags *f)
{
    struct local
    {
        uint32_t _scratch;                  //@ R072
    } l = { 1U };

    return b->_length + b->capacity + w->_raw + f->_armed + f->ready + l._scratch;
}
