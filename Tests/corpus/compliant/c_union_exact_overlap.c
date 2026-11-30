/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_union_exact_overlap.c
* Description: Compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 (19.1) compliant: assignments between members of one union that the rule permits
   or that do not overlap at all. Exception 1 allows an assignment between two objects
   that overlap exactly and have compatible types once qualifiers are set aside -- two
   members of one type, a typedef of it, a const-qualified copy of it, or two elements at
   the same offset of two arrays of one type. Two elements at different offsets occupy
   different bytes and do not overlap. An element of a POINTER member is not in the union
   at all: the store goes through the pointer, whether the union is reached through a
   pointer or named as an object, and whether the element is read by a subscript or by
   '*'. Until 2026-10-16 every one of these was reported. */
#include <stdint.h>

typedef int32_t word_t;

union cell                                   //@ R133
{
    int32_t        whole;
    int32_t        alias;
    word_t         named;
    const int32_t  fixed;
    int16_t        halves[4];
    int16_t        other_halves[4];
    int32_t*       first;
    int32_t*       second;
};

static int32_t exact_overlaps(void);
static int32_t exact_overlaps(void)
{
    union cell c = { 0 };

    c.whole = c.alias;
    c.whole = c.named;
    c.alias = c.fixed;
    c.halves[1] = c.other_halves[1];

    return (int32_t)c.halves[1];
}

static int32_t disjoint_elements(void);
static int32_t disjoint_elements(void)
{
    union cell c = { 0 };

    c.halves[1] = c.other_halves[0];
    c.halves[0] = c.other_halves[3];

    return (int32_t)c.halves[1];
}

static void through_pointer_members(union cell* c);
static void through_pointer_members(union cell* c)
{
    c->first[1] = c->second[0];
}

static void pointer_members_of_object(const union cell* c);
static void pointer_members_of_object(const union cell* c)
{
    union cell local = *c;

    local.first[2] = local.second[0];
    *local.first   = *local.second;
}
