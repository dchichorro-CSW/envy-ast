/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_abort.c
* Description: Compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 compliant: the _Noreturn function ends the program and never returns. */
static _Noreturn void fatal(void);
static _Noreturn void fatal(void)
{
    __builtin_abort();      //@ R202
}
