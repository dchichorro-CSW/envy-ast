/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_recursion_sum.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.2 (R016).
********************************************************************************
*/

/* R016 non-compliant: a recursive sum. */
static int sum_rec(int n);                  //@ R207 R207
static int sum_rec(int n) //@ R016 R207 R207
{
    int r = 0;                              //@ R207
    if (n > 0)
    {
        r = n + sum_rec(n - 1);
    }
    return r;
}
