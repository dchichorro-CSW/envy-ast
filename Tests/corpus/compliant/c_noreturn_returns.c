/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_returns.c
* Description: Compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 compliant: the function returns to its caller normally. */
static void store(int *p, int v);           //@ R207 R207
static void store(int *p, int v)            //@ R207 R207
{
    *p = v;
}
