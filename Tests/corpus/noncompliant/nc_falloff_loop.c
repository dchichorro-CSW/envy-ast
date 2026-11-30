/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_falloff_loop.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 non-compliant: the loop finishes and control drops off the end. */
static int total(const int *a, int n);      //@ R207 R207 R207
static int total(const int *a, int n)   //@ R018 R207 R207 R207
{
    int sum = 0;                            //@ R207
    int i = 0;                              //@ R207
    while (i < n)
    {
        sum = sum + a[i];
        i = i + 1;
    }
}
