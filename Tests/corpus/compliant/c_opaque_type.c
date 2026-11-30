/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_opaque_type.c
* Description: Compliant case for MISRA C:2025 Dir 4.8 (R208).
********************************************************************************
*/

/* R208 (Dir 4.8) compliant: the type this file only points to is incomplete here, and the
   type whose definition it can see is one it actually reaches into.

   The third function is the shape that must stay silent for a different reason: a record
   defined in *this* file is one the file plainly needs to see, so hiding it would be
   meaningless. */

#include "c_opaque_type.h"

/* Incomplete in this unit, so the pointer is already the opaque handle wanted. */
static void hand_on(const struct Session* session);
static void hand_on(const struct Session* session)
{
    (void)session;
}

/* Reached into, so seeing the definition is exactly right. */
static uint32_t used_bytes(const struct Buffer* buffer);
static uint32_t used_bytes(const struct Buffer* buffer)
{
    return buffer->used;
}

/* Defined here: nothing to hide from the file that writes it. */
struct Local
{
    uint32_t value;
};

static void keep(const struct Local* local);
static void keep(const struct Local* local)
{
    (void)local;
}
