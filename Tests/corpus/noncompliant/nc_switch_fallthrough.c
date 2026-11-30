/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_fallthrough.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 non-compliant: case 0 falls through into case 1 (no break). */
static int classify(int x);                 //@ R207 R207
static int classify(int x)                  //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; //@ R010
        case 1:  r = 2; break;
        default: r = 9; break;
    }
    return r;
}
