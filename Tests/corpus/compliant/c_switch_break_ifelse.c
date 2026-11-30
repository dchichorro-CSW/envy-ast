/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_break_ifelse.c
* Description: Compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 compliant: both arms of the clause's if/else break out of the switch. */
static void route(int x, int *out);         //@ R207 R207
static void route(int x, int *out)          //@ R207 R207
{
    switch (x)
    {
        case 0:
            if (x > 0)
            {
                *out = 1;
                break;
            }
            else
            {
                *out = 2;
                break;
            }
        default:
            *out = 9;
            break;
    }
}
