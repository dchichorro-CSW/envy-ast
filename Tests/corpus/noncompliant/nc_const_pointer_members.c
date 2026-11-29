/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_const_pointer_members.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 (8.13) non-compliant: pointers the object holds are read and only read -- tested,
   followed, copied into a pointer to const -- so the parameter could point at a
   const-qualified type on either reading of the rule. */
#include <stddef.h>
#include <stdint.h>

struct node
{
    uint8_t*     buf;
    uint32_t     len;
    struct node* next;
};

static uint32_t length_if_linked(struct node* p)        //@ R086
{
    return (p->next != NULL) ? p->len : 0U;
}

static uint8_t first_byte(struct node* p)               //@ R086
{
    return *p->buf;
}

static uint8_t first_via_view(struct node* p)           //@ R086
{
    const uint8_t* view = p->buf;

    return view[0];
}

static uint32_t next_length(struct node* p)             //@ R086
{
    return p->next->len;
}

static uint32_t readers(struct node* list);
static uint32_t readers(struct node* list)
{
    return length_if_linked(list) + (uint32_t)first_byte(list) +
           (uint32_t)first_via_view(list) + next_length(list);
}
