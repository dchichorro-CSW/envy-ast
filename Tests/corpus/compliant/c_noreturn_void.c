/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_void.c
* Description: Compliant case for MISRA C:2025 Rule 17.10 (R023).
********************************************************************************
*/

/* R023 compliant: a _Noreturn function correctly returns void. */
static _Noreturn void halt(void);
static _Noreturn void halt(void)
{
    for (;;)
    {
    }
}
