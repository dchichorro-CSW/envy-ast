/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_const_pointer_members.c
* Description: Compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 (8.13) compliant, as the rule is read here: a pointer the object holds, read out
   and written through, counts as the parameter being used to modify an object. Each of
   these would compile with the parameter pointing at const -- C's const covers the
   object, not what its members point at -- so a shallow reading would report all five.
   The user took the deep reading on 2026-10-17 (73.1), and it is pinned here. */
#include <stdint.h>
#include <string.h>

struct node
{
    uint8_t*     buf;
    uint32_t     len;
    struct node* next;
};

static void write_member_target(struct node* p)
{
    *p->buf = 0U;
}

static void write_next(struct node* p)
{
    p->next->len = 0U;
}

static void write_copy(struct node* p)
{
    uint8_t* q = p->buf;

    q[1] = 2U;
}

static void clear_buffer(struct node* p, size_t count)
{
    (void)memset(p->buf, 0, count);
}

static void write_assigned(struct node* p)
{
    uint8_t* q;

    q    = p->buf;
    q[0] = 1U;
}

static void writers(struct node* list);
static void writers(struct node* list)
{
    write_member_target(list);
    write_next(list);
    write_copy(list);
    clear_buffer(list, 4U);
    write_assigned(list);
}
