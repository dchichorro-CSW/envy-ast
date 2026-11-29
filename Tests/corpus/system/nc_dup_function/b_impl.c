/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b_impl.c
* Description: Source file of the whole-program case nc_dup_function.
********************************************************************************
*/

/* The second external definition of compute — the duplicate 8.6 forbids. */
int compute(void);   //@ R088 R207

int compute(void)                           //@ R207
{
    return 2;
}
