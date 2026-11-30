/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_read_counter.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant: the counter is read in the body but never modified there. */
static int last_positive(const int *a, int n); //@ R207 R207 R207
static int last_positive(const int *a, int n) //@ R207 R207 R207
{
    int last = -1;                          //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)
    {
        if (a[i] > 0)
        {
            last = i;
        }
    }
    return last;
}
