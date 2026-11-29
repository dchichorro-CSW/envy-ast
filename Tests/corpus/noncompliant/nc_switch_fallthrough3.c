/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_fallthrough3.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 non-compliant: a middle case falls through to the next. */
static int band(int x);                     //@ R207 R207
static int band(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 1:  r = 1; break;
        case 2:  r = 2; //@ R010
        case 3:  r = 3; break;
        default: r = 0; break;
    }
    return r;
}
