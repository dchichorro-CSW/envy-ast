/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_while_no_counter.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant: 14.1 targets for-loop counters; a while loop has none to flag. */
static int countdown(int n);                //@ R207 R207
static int countdown(int n)                 //@ R207 R207
{
    int i = n;                              //@ R207
    while (i > 0)
    {
        i = i - 1;
    }
    return i;
}
