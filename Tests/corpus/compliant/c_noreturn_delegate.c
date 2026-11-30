/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_delegate.c
* Description: Compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 compliant: delegates to another _Noreturn function, so it never returns. */
static _Noreturn void terminate_now(void);
static _Noreturn void shutdown_all(void);
static _Noreturn void shutdown_all(void)
{
    terminate_now();
}
