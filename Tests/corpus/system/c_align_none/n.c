/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: n.c
* Description: Source file of the whole-program case c_align_none.
********************************************************************************
*/

/* Declares the same external object, also without alignment, and uses it — so it is
   genuinely shared between the two units. */
extern int counter;   //@ R088 R207

int n_first(void);   //@ R088 R207
int n_second(void);   //@ R088 R207

int n_first(void)                           //@ R207
{
    return counter;
}

int n_second(void)                          //@ R207
{
    return counter + 1;
}
