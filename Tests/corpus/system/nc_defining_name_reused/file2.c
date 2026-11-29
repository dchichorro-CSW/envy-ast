/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: file2.c
* Description: Source file of the whole-program case nc_defining_name_reused.
********************************************************************************
*/

/* The reuses. Each name below already defines something with linkage in file1.c. */

extern void baz(void);   //@ R088

/* 'foo' has external linkage in file1.c, so reusing it for anything -- even a
   different entity with internal linkage -- is non-compliant. */
static void foo(void)          //@ R070
{
    /* 'count' has no linkage here, but file1.c defines it with external linkage. */
    int count = 1;             //@ R070 R207

    /* 'index' has no linkage in both files, so it is free to repeat. */
    int index = count;                      //@ R207

    (void)index;
}

/* 'tally' has internal linkage in file1.c -- Advisory rather than Required. */
static int tally = 2;          //@ R071 R207

void baz(void)
{
    foo();
    tally = 3;
}
