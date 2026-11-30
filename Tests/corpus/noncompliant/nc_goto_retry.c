/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_retry.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.1 (R002).
********************************************************************************
*/

/* R002 non-compliant: a backward goto used as an ad-hoc loop. */
static int sum_to(int n);                   //@ R207 R207
static int sum_to(int n)                    //@ R207 R207
{
    int i = 0;                              //@ R207
    int s = 0;                              //@ R207
retry:
    s = s + i;
    i = i + 1;
    if (i <= n)
    {
        goto retry; //@ R002 R003
    }
    return s;
}
