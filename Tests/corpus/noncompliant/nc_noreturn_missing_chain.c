/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_missing_chain.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 non-compliant: delegates to a _Noreturn function and so never returns. */
static _Noreturn void halt_now(void);
static void give_up(void);
static void give_up(void)   //@ R024
{
    halt_now();
}
