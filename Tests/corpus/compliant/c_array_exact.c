/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_exact.c
* Description: Compliant case for MISRA C:2025 Rule 17.5 (R019).
********************************************************************************
*/

/* R019 compliant: the argument provides exactly the declared number of elements. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int exact[10];                          //@ R207
    fill(exact);
}
