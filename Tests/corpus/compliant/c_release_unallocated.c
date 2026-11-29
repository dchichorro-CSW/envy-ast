/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_release_unallocated.c
* Description: Compliant case for MISRA C:2025 Rule 22.2 (R175).
********************************************************************************
*/

/* R175 compliant: only storage the library allocated is released. What the rule can
   prove is that an address-of, an array or a string literal never came from an
   allocator; a pointer that did is untouched, whatever route it took.

   Rule 21.3 bans the allocation functions outright, so R150 fires on every call — this
   file is compliant with 22.2, which is what it is here to show. */

#include <stdlib.h>

static void release_what_was_allocated(void);
static void release_what_was_allocated(void)
{
    void* p = malloc(32U);              //@ R150
    void* q = calloc(4U, 8U);           //@ R150

    free(p);                            //@ R150
    free(q);                            //@ R150
}

static void release_through_another_name(void);
static void release_through_another_name(void)
{
    void* p = malloc(32U);              //@ R150
    void* alias;

    alias = p;

    free(alias);                        //@ R150
}

static void grow_then_release(void);
static void grow_then_release(void)
{
    void* p = malloc(32U);              //@ R150

    p = realloc(p, 64U);                //@ R150

    free(p);                            //@ R150
}
