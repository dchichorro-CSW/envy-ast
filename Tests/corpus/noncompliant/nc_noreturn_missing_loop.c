/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_missing_loop.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 non-compliant: the function never returns but is not declared _Noreturn. */
static void spin_forever(void);
static void spin_forever(void)   //@ R024
{
    for (;;)
    {
    }
}
