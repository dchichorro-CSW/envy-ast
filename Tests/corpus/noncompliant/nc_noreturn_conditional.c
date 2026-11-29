/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_noreturn_conditional.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 non-compliant: only the positive branch loops forever, so every other
   value returns and the _Noreturn promise is broken. */
static _Noreturn void maybe_quit(int x);    //@ R207
static _Noreturn void maybe_quit(int x)   //@ R022 R207
{
    if (x > 0)
    {
        for (;;)
        {
        }
    }
    return;
}
