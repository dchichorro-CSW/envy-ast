/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_default_middle.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.5 (R012).
********************************************************************************
*/

/* R012 non-compliant: the default label is between case labels. */
static int mid(int x);                      //@ R207 R207
static int mid(int x)                       //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; break;
        default: r = 9; break; //@ R012
        case 1:  r = 2; break;
    }
    return r;
}
