/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: file1.c
* Description: Source file of the whole-program case nc_defining_name_reused.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9): the standard's own example, split across two files.

   file1.c defines the names. Nothing here is at fault -- the rule reports the *reuse*,
   not the definition that came first. */

extern int count;   //@ R088 R207
extern void foo(void);   //@ R088
extern void bar(void);   //@ R088

int count = 0;                              //@ R207

void foo(void)
{
    int index = 1;      /* no linkage, and unique -- compliant */ //@ R207

    count = index;
}

/* An internal-linkage definition, for Rule 5.9. */
static int tally = 0;                       //@ R207

void bar(void)
{
    tally = count;
}
