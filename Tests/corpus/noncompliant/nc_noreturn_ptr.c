/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_ptr.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.10 (R023).
********************************************************************************
*/

/* R023 non-compliant: _Noreturn function returning a pointer. */
static _Noreturn int* forever(void);   //@ R023 R207
static _Noreturn int* forever(void) //@ R023 R207
{
    for (;;)
    {
    }
}
