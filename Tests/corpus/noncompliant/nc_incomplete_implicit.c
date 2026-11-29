/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_incomplete_implicit.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.2 (R105).
********************************************************************************
*/

/* R105 (11.2) non-compliant: a pointer to an incomplete type converted where the language
   needs no cast for it -- to a generic pointer in an initialiser, an argument and a
   return -- and to the integer types meant for holding a pointer, which Rule 11.4 excepts
   for a pointer to an OBJECT and Rule 11.2 does not except at all. The same conversion
   written as '( void *) handle' was always reported; the implicit forms and the
   pointer-sized integers were not. */
#include <stdint.h>

struct handle;

static void keep(const void* opaque);
static void keep(const void* opaque)
{
    (void)opaque;
}

static void* as_generic(struct handle* h);
static void* as_generic(struct handle* h)
{
    return h;                                       //@ R105
}

static void hide(struct handle* h, const struct handle* view);
static void hide(struct handle* h, const struct handle* view)
{
    const void* generic = h;                        //@ R105
    const void* seen    = view;                     //@ R105
    uintptr_t   bits    = ( uintptr_t ) h;          //@ R105
    intptr_t    signed_bits = ( intptr_t ) h;       //@ R105

    keep(h);                                        //@ R105
    keep(as_generic(h));
    (void)generic;
    (void)seen;
    (void)bits;
    (void)signed_bits;
}
