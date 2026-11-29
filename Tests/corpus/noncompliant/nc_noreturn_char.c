/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_char.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.10 (R023).
********************************************************************************
*/

/* R023 non-compliant: _Noreturn function returning char. */
static _Noreturn char loop_forever(void);   //@ R023
static _Noreturn char loop_forever(void) //@ R023
{
    for (;;)
    {
    }
}
