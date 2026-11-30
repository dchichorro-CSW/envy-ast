/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_overlapping_assignment.c
* Description: Compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 compliant: nothing is assigned or copied to an object that overlaps it.

   Both shapes the rule reaches are here. An assignment between union members, which
   overlap by definition; and a copy between slices of one array, where memcpy is
   undefined and memmove is the answer — MISRA C states the rule generally and
   excepts memmove by name, and MISRA C++ Rule 8.18.1 amplifies it into exactly
   these two.

   The C++ side has no fixture of its own for the same reason it has no compliant
   form: Rule 12.3.1 bans the union and Rule 24.5.2 bans the memory functions, so
   nothing demonstrating compliance can be written without a marker. Its must-not-
   fire cases are asserted in nc_cpp_overlapping_copy.cpp instead.

   The union definition is reported by R133 (19.2), which is a separate matter and a
   separate fixture — this one is about assignments, so it uses a union declared in
   its companion header where the main-file guard keeps 19.2 quiet. */
#include <string.h>

#include "c_overlapping_assignment.h"

static void mix(union Word* w, const union Word* other);
static void mix(union Word* w, const union Word* other)
{
    union Word local;
    int        held = 0;   //@ R207

    /* Reading a member into an object of its own, then writing the other, is the
       arrangement the rule asks for. */
    local.whole = 0;
    held        = local.whole;
    local.half  = (short)held;

    /* Two different union objects do not overlap. */
    *w = *other;

    /* The same member on both sides overlaps exactly and has one type, which the
       rule's first exception permits. */
    w->whole = w->whole;
}

static void shift(short values[20]);
static void shift(short values[20])
{
    /* memmove is defined for overlapping ranges, which is the whole difference. */
    (void)memmove(&values[0], &values[1], 10U * sizeof(values[0]));
    (void)memmove(&values[1], &values[0], 10U * sizeof(values[0]));

    /* And memcpy is fine where the two ranges share no byte. */
    (void)memcpy(&values[0], &values[5], 5U * sizeof(values[0]));
}

static void between_arrays(short into[20], const short from[20]);
static void between_arrays(short into[20], const short from[20])
{
    /* Two different objects: nothing here says they overlap. */
    (void)memcpy(&into[0], &from[1], 10U * sizeof(into[0]));
}
