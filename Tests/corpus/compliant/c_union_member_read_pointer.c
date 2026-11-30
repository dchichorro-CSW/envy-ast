/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_union_member_read_pointer.c
* Description: Compliant case for MISRA C:2025 Rule 19.3 (R134).
********************************************************************************
*/

/* R134 (19.3) compliant: writing through a POINTER member of a union sets no member of
   it. 'l.slots[ 1 ] = 0' and 'l.item->value = 3' store into whatever the pointer
   addresses; they read the member, and leave the union holding what it held -- here
   all of another union's value, copied in whole -- so reading any member afterwards
   reads one that was set. Until 2026-10-16 such a store made the pointer member the
   one last written, and the read that followed was reported. */
#include <stddef.h>
#include <stdint.h>

struct sample
{
    int32_t value;
};

union link                                    //@ R133
{
    struct sample* item;
    int32_t*       slots;
};

static int32_t through_subscript(const union link* source);
static int32_t through_subscript(const union link* source)
{
    union link l = *source;

    l.slots[1] = 0;

    return l.item->value;
}

static int32_t through_arrow(const union link* source);
static int32_t through_arrow(const union link* source)
{
    union link l;

    l             = *source;
    l.item->value = 3;

    return l.slots[0];
}

static int32_t after_several(const union link* source);
static int32_t after_several(const union link* source)
{
    union link l = *source;

    *l.slots   = 4;
    l.slots[2] = 5;

    return (l.item != NULL) ? 1 : 0;
}

static int32_t union_member_read_pointer(const union link* source);
static int32_t union_member_read_pointer(const union link* source)
{
    return through_subscript(source) + through_arrow(source) + after_several(source);
}
