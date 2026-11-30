/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_returns.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 non-compliant: a _Noreturn function returns to its caller. */
static _Noreturn void quit(void);
static _Noreturn void quit(void)   //@ R022
{
    return;
}
