/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_terminating_loop.c
* Description: Compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 compliant: the loop can exit, so control returns to the caller. */
static void count_down(int n);              //@ R207
static void count_down(int n)               //@ R207
{
    int i = n;                              //@ R207
    while (i > 0)
    {
        i = i - 1;
    }
}
