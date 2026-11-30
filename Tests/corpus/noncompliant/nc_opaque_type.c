/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_opaque_type.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.8 (R208).
********************************************************************************
*/

/* R208 (Dir 4.8) — a structure this file only ever points to, whose definition it can
   nevertheless see.

   The question is about *this* translation unit, which is what makes it answerable: does
   this unit use the type's completeness? Every way of doing so is a node — reaching a
   member, asking its size, declaring one by value, dereferencing a pointer to it, indexing
   one. Where none of them occurs, the definition the unit sees is one it does not need,
   and declaring the type incomplete would turn the pointer into an opaque handle.

   Reported at the first place this file names the type, not at the definition: the
   definition is in a header, and the line that has to change is the one here. */

#include "nc_opaque_type.h"

/* Only ever passed through, so the definition is not needed here. */
static void hand_on(const struct Session* session);         //@ R208
static void hand_on(const struct Session* session)
{
    (void)session;
}

static struct Session* pick(struct Session* first, struct Session* second, int32_t which);
static struct Session* pick(struct Session* first, struct Session* second, int32_t which)
{
    return (which != 0) ? first : second;
}

/* Reached into, so this one is not reported — the definition is needed. */
static uint32_t identify(const struct Buffer* buffer);
static uint32_t identify(const struct Buffer* buffer)
{
    return buffer->used;
}

/* Asked for its size, so this one is needed too. */
static uint32_t counter_size(const struct Counter* counter);
static uint32_t counter_size(const struct Counter* counter)
{
    (void)counter;

    return (uint32_t)sizeof(struct Counter);
}
