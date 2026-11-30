/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_align_external.
********************************************************************************
*/

/* Declares the same external object without the alignment a.c gives it — the
   inconsistency that Rule 8.15 forbids. */
extern int shared_buf[64];   //@ R088 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int b_first(void);   //@ R088 R207
int b_second(void);   //@ R088 R207

int b_first(void)                           //@ R207
{
    return shared_buf[1];
}

int b_second(void)                          //@ R207
{
    return shared_buf[1] + 1;
}
