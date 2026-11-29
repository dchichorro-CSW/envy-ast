/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: decl.c
* Description: Source file of the whole-program case c_used_type.
********************************************************************************
*/

/* R053 / R054 compliant: every type and tag below is written somewhere.

   The anonymous struct is the fix Rule 2.4 asks for — no tag at all, so there is
   none to be unused. The named tag beside it is genuinely referenced, by the
   self-pointer inside it and by a declaration that spells 'struct node' out. */

typedef int count_t;   //@ R207

typedef struct
{
    count_t key;
    count_t val;
} record_t;

struct node
{
    struct node* next;
    count_t      value;
};

extern int report(void);   //@ R088 R207

int report(void)                            //@ R207
{
    record_t    record;
    struct node head;

    head.next  = &head;
    head.value = 1;
    record.key = head.value;
    record.val = 2;

    return record.key + record.val;
}
