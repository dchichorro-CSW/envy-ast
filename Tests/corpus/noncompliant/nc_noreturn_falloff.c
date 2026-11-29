/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_falloff.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 non-compliant: a _Noreturn function reaches the end of its body. */
static _Noreturn void finish(int *p);       //@ R207
static _Noreturn void finish(int *p)   //@ R022 R207
{
    *p = 0;
}
