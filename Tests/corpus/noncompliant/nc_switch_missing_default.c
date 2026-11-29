/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_missing_default.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.4 (R011).
********************************************************************************
*/

/* R011 non-compliant: three cases but still no default. */
static int band(int v);                     //@ R207 R207
static int band(int v)                      //@ R207 R207
{
    int r = -1;                             //@ R207
    switch (v) //@ R011
    {
        case 1:  r = 1; break;
        case 2:  r = 2; break;
        case 3:  r = 3; break;
    }
    return r;
}
