/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_overlapping_assignment.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 non-compliant: an assignment between two members of the same union. They
   share storage by definition, so the assignment copies an object onto itself and
   the order the bytes move in is not defined.

   Each line carries R133 as well: the union these members belong to is itself what
   Rule 19.2 advises against, and the definition is where that is reported. */
#include <string.h>

union Word //@ R133
{
    short  half;                            //@ R207
    int    whole;                           //@ R207
    char   bytes[4];
};

static void mix(union Word* w);
static void mix(union Word* w)
{
    union Word local;

    local.whole = 0;

    /* Two members of one union object. */
    local.half = (short)local.whole; //@ R132

    /* The same through a pointer: the object is spelled the same way on both sides. */
    w->whole = (int)w->half; //@ R132

    /* An array member overlaps the scalar ones just as much. */
    local.whole = (int)local.bytes[0]; //@ R132
}

/* The rule's other shape: a slice of an array copied over an overlapping slice of
   the same array. memcpy fixes no order on the bytes it moves, so an element can be
   overwritten before it has been read; memmove is defined for exactly this and is
   what the rule's second exception names. */
static void shift(short values[20]);
static void shift(short values[20])
{
    /* Ten elements moved back by one: two bytes apart, twenty bytes long. */
    (void)memcpy(&values[0], &values[1], 10U * sizeof(values[0]));  //@ R132

    /* And the other way along. */
    (void)memcpy(&values[1], &values[0], 10U * sizeof(values[0]));  //@ R132
}
