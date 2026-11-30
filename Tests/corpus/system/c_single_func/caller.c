/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: caller.c
* Description: Source file of the whole-program case c_single_func.
********************************************************************************
*/

/* Declares helper (defined in lib.c) and calls it — no second definition. */
int helper(int x);   //@ R088 R207 R207

int go(void);   //@ R088 R207

int go(void)                                //@ R207
{
    return helper(1);
}
