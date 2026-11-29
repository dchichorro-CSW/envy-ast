/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a_impl.c
* Description: Source file of the whole-program case nc_dup_function.
********************************************************************************
*/

/* R040: compute is defined here and again in b_impl.c. */
int compute(void);   //@ R088 R207

int compute(void)   //@ R040 R207
{
    return 1;
}
