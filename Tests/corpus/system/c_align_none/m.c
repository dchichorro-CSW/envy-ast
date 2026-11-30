/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: m.c
* Description: Source file of the whole-program case c_align_none.
********************************************************************************
*/

/* R039 compliant: neither this definition nor n.c's declaration is aligned, so
   there is no alignment to be inconsistent about. */
extern int counter;   //@ R088 R207
int counter = 0;                            //@ R207
