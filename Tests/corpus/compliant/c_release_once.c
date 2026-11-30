/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_release_once.c
* Description: Compliant case for MISRA C:2025 Rule 22.2 (R175).
********************************************************************************
*/

/* R175 (22.2) compliant: storage reached through a pointer is whatever the pointer
   addresses, so an element's address, a dereference, and a member reached by '->' may all
   be the allocated block itself -- each was reported until 2026-10-16. And a second release
   that is not one: the pointer given NULL in between, a cleanup label a goto reaches, another
   case of a switch, a pointer reset through its address, a block realloc failed to move, and
   a pointer the code only releases when it is not the local buffer.

   Rule 21.3 bans the allocation functions outright, so R150 fires on every call; this file
   is compliant with 22.2, which is what it is here to show. */

#include <stdint.h>
#include <stdlib.h>

struct node
{
    uint8_t head[8];
    int32_t value;
};

static void reset_pointer(uint8_t** pointer);

static void freed_through_its_first_element(void);
static void freed_through_its_first_element(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(&block[0]);                            //@ R150
}

static void freed_through_a_dereference(void);
static void freed_through_a_dereference(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(&*block);                              //@ R150
}

static void freed_through_its_first_member(struct node* item);
static void freed_through_its_first_member(struct node* item)
{
    free(item->head);                           //@ R150
}

static void freed_through_its_member_address(struct node* item);
static void freed_through_its_member_address(struct node* item)
{
    free(&item->head);                          //@ R150
}

static void cleared_between(void);
static void cleared_between(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(block);                                //@ R150
    block = NULL;
    free(block);                                //@ R150
}

static int32_t released_at_a_label(int32_t fail);
static int32_t released_at_a_label(int32_t fail)
{
    uint8_t* block = malloc(8U);                //@ R150

    if (fail != 0)
    {
        goto failed;                            //@ R002
    }

    free(block);                                //@ R150
    return 0;

failed:
    free(block);                                //@ R150
    return 1;
}

static void released_in_one_case(int32_t which);
static void released_in_one_case(int32_t which)
{
    uint8_t* block = malloc(8U);                //@ R150
    int32_t  count = 0;

    switch (which)
    {
    case 1:
        count = 1;
        free(block);                            //@ R150
        break;
    default:
        free(block);                            //@ R150
        break;
    }

    (void)count;
}

static void reset_between(void);
static void reset_between(void)
{
    uint8_t* block = malloc(8U);                //@ R150

    free(block);                                //@ R150
    reset_pointer(&block);
    free(block);                                //@ R150
}

static void released_when_not_moved(void);
static void released_when_not_moved(void)
{
    uint8_t* block = malloc(8U);                //@ R150
    uint8_t* grown = realloc(block, 16U);       //@ R150

    if (grown == NULL)
    {
        free(block);                            //@ R150
    }
    else
    {
        free(grown);                            //@ R150
    }
}

static void released_unless_local(void);
static void released_unless_local(void)
{
    uint8_t  scratch[16] = { 0 };
    uint8_t* cursor      = scratch;

    if (cursor != scratch)
    {
        free(cursor);                           //@ R150
    }
}

static void sometimes_allocated(int32_t large);
static void sometimes_allocated(int32_t large)
{
    uint8_t  scratch[16] = { 0 };
    uint8_t* cursor      = scratch;

    if (large != 0)
    {
        cursor = malloc(64U);                   //@ R150
    }

    free(cursor);                               //@ R150
}

static void address_handed_out(void);
static void address_handed_out(void)
{
    uint8_t  scratch[16] = { 0 };
    uint8_t* cursor      = scratch;

    reset_pointer(&cursor);

    free(cursor);                               //@ R150
}
