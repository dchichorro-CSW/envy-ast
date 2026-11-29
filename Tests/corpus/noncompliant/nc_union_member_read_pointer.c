/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_member_read_pointer.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.3 (R134).
********************************************************************************
*/

/* R134 (19.3) non-compliant: a pointer member of a union read after another member was
   written. A store through 'l.slots[ 1 ]' or 'l.item->value' reads the pointer member
   to find where to store, and the member most recently set is the other one -- so the
   read is of a member that was not set, however the store looks. Until 2026-10-16 the
   store was taken as setting the pointer member, and the read it makes went
   unreported. A store through an element of an ARRAY member still sets that member. */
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
    int16_t        halves[4];
};

static void subscript_after_item(struct sample* s);
static void subscript_after_item(struct sample* s)
{
    union link l;

    l.item     = s;
    l.slots[1] = 0;                           //@ R134
}

static void arrow_after_slots(int32_t* buffer);
static void arrow_after_slots(int32_t* buffer)
{
    union link l;

    l.slots       = buffer;
    l.item->value = 1;                        //@ R134
}

static int32_t whole_after_element(void);
static int32_t whole_after_element(void)
{
    union link l;

    l.halves[1] = 2;

    return (l.item != NULL) ? 1 : 0;          //@ R134
}
