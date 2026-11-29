/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_missing_abort.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 non-compliant: every path ends by calling a non-returning primitive. */
static void die(void);
static void die(void)   //@ R024
{
    __builtin_abort();      //@ R202
}
