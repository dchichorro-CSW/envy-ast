/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_release_unallocated.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.2 (R175).
********************************************************************************
*/

/* R175 non-compliant: releasing storage the library never allocated. The first case is
   the standard's own example. None of these three can have come from malloc, calloc or
   realloc, whatever path the program took to reach them.

   The double-free half of the rule is not covered: whether a pointer still holds an
   allocated block needs paths this pass cannot follow.

   Rule 21.3 bans the allocation functions outright, so R150 fires on every call here as
   well; a fixture for this rule cannot avoid naming them. */

#include <stdlib.h>

static void free_an_object(void);
static void free_an_object(void)
{
    int a = 0;                              //@ R207

    free(&a);                           //@ R150 R175
}

static void free_an_array(void);
static void free_an_array(void)
{
    char buffer[16];

    buffer[0] = '\0';
    free(buffer);                       //@ R150 R175
}

static void realloc_a_literal(void);
static void realloc_a_literal(void)
{
    void* p = realloc("text", 32U);     //@ R079 R150 R175

    free(p);                            //@ R150
}
