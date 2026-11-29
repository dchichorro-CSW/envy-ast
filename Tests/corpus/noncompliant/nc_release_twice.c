/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_release_twice.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.2 (R175).
********************************************************************************
*/

/* R175 (22.2) non-compliant: a block released twice, read in order through one block of code
   with nothing between that gives the pointer a new value -- a second free, a realloc of what
   free already took back, a free in a branch after the first -- and storage a declaration
   owns, released through a member, an element, or a pointer that never holds anything else.

   Rule 21.3 bans the allocation functions outright, so R150 fires on every call here as
   well. */

#include <stdint.h>
#include <stdlib.h>

struct pair
{
    uint8_t bytes[8];
    int32_t count;
};

static void freed_twice(void);
static void freed_twice(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(block);                                //@ R150
    free(block);                                //@ R150 R175
}

static void reallocated_after_freeing(void);
static void reallocated_after_freeing(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(block);                                //@ R150
    block = realloc(block, 16U);                //@ R150 R175
    free(block);                                //@ R150
}

static void freed_again_in_a_branch(int32_t retry);
static void freed_again_in_a_branch(int32_t retry)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(block);                                //@ R150

    if (retry != 0)
    {
        free(block);                            //@ R150 R175
    }
}

static void member_of_a_local(void);
static void member_of_a_local(void)
{
    struct pair local = { 0 };

    free(local.bytes);                          //@ R150 R175
    free(&local.count);                         //@ R150 R175
}

static void element_of_a_local_array(void);
static void element_of_a_local_array(void)
{
    struct pair table[2] = { 0 };

    free(&table[1]);                            //@ R150 R175
}

static void pointer_that_only_holds_a_local(void);
static void pointer_that_only_holds_a_local(void)
{
    uint8_t  scratch[16] = { 0 };
    uint8_t* cursor      = scratch;

    free(cursor);                               //@ R150 R175
}

static void pointer_that_only_holds_an_object(void);
static void pointer_that_only_holds_an_object(void)
{
    struct pair  local  = { 0 };
    struct pair* cursor = &local;

    free(cursor);                               //@ R150 R175
}

static void reallocated_from_a_local(void);
static void reallocated_from_a_local(void)
{
    uint8_t  scratch[16] = { 0 };
    uint8_t* cursor      = &scratch[0];
    uint8_t* grown       = realloc(cursor, 32U); //@ R150 R175

    free(grown);                                //@ R150
}
