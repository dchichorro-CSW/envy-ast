/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: decl.c
* Description: Source file of the whole-program case nc_unused_type.
********************************************************************************
*/

/* R053 (2.3) / R054 (2.4): types and tags nothing in the program ever writes.

   Both cases come from the standard's own examples. The tag one is the subtler:
   'typedef struct record_t {...} record1_t;' names a tag that appears nowhere but
   the typedef that introduces it, so the tag could be left off entirely — which is
   exactly the compliant form c_used_type uses. */

typedef int local_type;                 //@ R053 R207

enum state { S_INIT, S_RUN, S_SLEEP };  //@ R054

typedef struct record_t                 //@ R054
{
    int key;                                //@ R207
    int val;                                //@ R207
} record1_t;

extern int report(void);   //@ R088 R207

int report(void)                            //@ R207
{
    record1_t record;

    record.key = 1;
    record.val = 2;

    return record.key + record.val;
}
