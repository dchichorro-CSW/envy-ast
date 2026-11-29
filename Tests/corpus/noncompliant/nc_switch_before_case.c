/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_before_case.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 non-compliant: a statement runs before the first case label. */
static int adjust(int x);                   //@ R207 R207
static int adjust(int x)                    //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R008
    {
        r = r + 1;   //@ R051
        case 0:  r = 10; break;
        default: r = 20; break;
    }
    return r;
}
