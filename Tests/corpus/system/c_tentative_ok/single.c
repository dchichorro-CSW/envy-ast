/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: single.c
* Description: Source file of the whole-program case c_tentative_ok.
********************************************************************************
*/

/* R040 compliant: a tentative definition followed by a real definition of the
   same object in one file is a single definition — 8.6 counts definitions per
   file, so this is fine. The leading declaration is Rule 8.4's requirement, and
   it also means the tentative definition is not itself reported for 8.4. */
extern int j;   //@ R088 R207
int j;                                      //@ R207
int j = 1;                                  //@ R207

int use(void);   //@ R088 R207

int use(void)                               //@ R207
{
    return j;
}
