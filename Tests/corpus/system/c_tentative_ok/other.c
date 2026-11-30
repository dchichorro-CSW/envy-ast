/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: other.c
* Description: Source file of the whole-program case c_tentative_ok.
********************************************************************************
*/

/* A second unit that references j. It has to stay external for Rule 8.6 to apply at
   all, and an external object no other unit touches is Rule 8.7's finding — so the
   fixture would otherwise trade one rule's coverage for another's noise. */
extern int j;   //@ R088 R207

int other_use(void);   //@ R088 R207

int other_use(void)                         //@ R207
{
    return j;
}
