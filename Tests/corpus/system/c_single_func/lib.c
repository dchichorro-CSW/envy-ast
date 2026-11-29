/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: lib.c
* Description: Source file of the whole-program case c_single_func.
********************************************************************************
*/

/* R040 compliant: helper is defined here once; caller.c only declares it. */
int helper(int x);   //@ R088 R207 R207

int helper(int x)                           //@ R207 R207
{
    return x + 1;
}
