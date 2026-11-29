/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cond_bool.c
* Description: Compliant case for MISRA C:2025 Rule 14.4 (R030).
********************************************************************************
*/

/* R030 compliant: a _Bool condition is essentially Boolean. */
static int pick(int a, int b);              //@ R207 R207 R207
static int pick(int a, int b)               //@ R207 R207 R207
{
    _Bool bigger = a > b;
    int r = 0;                              //@ R207
    if (bigger)
    {
        r = 1;
    }
    return r;
}
