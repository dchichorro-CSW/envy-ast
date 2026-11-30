/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_larger.c
* Description: Compliant case for MISRA C:2025 Rule 17.5 (R019).
********************************************************************************
*/

/* R019 compliant: a larger array satisfies the declared minimum. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int big[20];                            //@ R207
    fill(big);
}
