/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_atomic_initialisation.c
* Description: Compliant case for MISRA C:2025 Rule 9.7 (R095).
********************************************************************************
*/

/* R095 compliant: every automatic atomic object is initialised before it is accessed,
   by one of the two forms the amplification permits — an initialiser in the declaration
   or a call to atomic_init. An object of static storage duration is exempt outright:
   the language zero-initialises it and the standard says that is sufficient. */

#include <stdatomic.h>

static _Atomic int g_shared;

static int initialised_in_the_declaration(void); //@ R207
static int initialised_in_the_declaration(void) //@ R207
{
    _Atomic int counter = 0;

    return counter;
}

static int initialised_by_the_library(int start); //@ R207 R207
static int initialised_by_the_library(int start) //@ R207 R207
{
    _Atomic int counter;

    atomic_init(&counter, start);

    return atomic_load(&counter);
}

static int static_storage_needs_nothing(void); //@ R207
static int static_storage_needs_nothing(void) //@ R207
{
    /* Zero-initialised by the language, which the amplification calls sufficient. */
    return atomic_load(&g_shared);
}
