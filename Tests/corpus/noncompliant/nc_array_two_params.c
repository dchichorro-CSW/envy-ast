/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_array_two_params.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.5 (R019).
********************************************************************************
*/

/* R019 non-compliant: the first argument fits, the second is too small. */
static void combine(int a[4], int b[8]);
static void run(void);
static void run(void)
{
    int ok[4];                              //@ R207
    int bad[2];                             //@ R207
    combine(ok, bad);   //@ R019
}
