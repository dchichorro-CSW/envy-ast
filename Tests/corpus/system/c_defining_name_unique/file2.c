/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: file2.c
* Description: Source file of the whole-program case c_defining_name_unique.
********************************************************************************
*/

/* The same local name again, and a static one, both with no linkage anywhere. */

extern int total_count;   //@ R088 R207
extern int spare_count;   //@ R088 R207
extern void report(void);   //@ R088

int spare_count = 0;                        //@ R207

static int report_tally = 0;                //@ R207

void report(void)
{
    int        index = 2;   /* repeats file1.c's local — no linkage either side */ //@ R207
    static int nbytes = 0;  /* a static local still has no linkage */ //@ R207

    nbytes       = index + total_count + spare_count;
    report_tally = nbytes;
}

int report_total(void);   //@ R088 R207

int report_total(void)                      //@ R207
{
    return report_tally;   /* a second reader, so 8.9 has nothing to suggest */
}
