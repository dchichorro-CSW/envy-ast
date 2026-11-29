/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_array_small.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.5 (R019).
********************************************************************************
*/

/* R019 non-compliant: the array argument is smaller than the parameter declares. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int small[5];                           //@ R207
    fill(small);   //@ R019
}
