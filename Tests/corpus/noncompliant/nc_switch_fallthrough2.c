/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_fallthrough2.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 non-compliant: the default clause has no terminating break. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 1:  r = 1; break;
        default: r = 9; //@ R010
    }
    return r;
}
