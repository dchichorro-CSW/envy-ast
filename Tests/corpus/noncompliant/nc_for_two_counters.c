/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_two_counters.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant: the loop advances two counters (i upward, j downward);
   a well-formed for loop is driven by a single counter. */
static int palindrome_diff(const int *a, int n); //@ R207 R207 R207
static int palindrome_diff(const int *a, int n) //@ R207 R207 R207
{
    int i;                                  //@ R207
    int j;                                  //@ R207
    int diff = 0;                           //@ R207
    for (i = 0, j = n - 1; i < j; i++, j--)   //@ R028 R045 R045 R118
    {
        diff = diff + (a[i] - a[j]);
    }
    return diff;
}
