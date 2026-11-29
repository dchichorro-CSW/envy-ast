/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_counter_incr.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant: the counter is bumped again inside the body. */
static int find_zero(const int *a, int n);  //@ R207 R207 R207
static int find_zero(const int *a, int n)   //@ R207 R207 R207
{
    int found = -1;                         //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)   //@ R028
    {
        if (a[i] == 0)
        {
            found = i;
            i++;
        }
    }
    return found;
}
