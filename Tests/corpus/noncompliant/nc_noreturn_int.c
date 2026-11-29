/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_int.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.10 (R023).
********************************************************************************
*/

/* R023 non-compliant: _Noreturn function with a non-void return type. */
static _Noreturn int spin(void);   //@ R023 R207
static _Noreturn int spin(void) //@ R023 R207
{
    for (;;)
    {
    }
}
