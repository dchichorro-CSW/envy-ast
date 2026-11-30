/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_noreturn_call.c
* Description: Compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 compliant: a clause ending in a _Noreturn call cannot fall through. */
static _Noreturn void panic(void);
static void guard(int x, int *out);         //@ R207 R207
static void guard(int x, int *out)          //@ R207 R207
{
    switch (x)
    {
        case 0:
            panic();
        default:
            *out = 0;
            break;
    }
}
