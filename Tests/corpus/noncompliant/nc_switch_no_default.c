/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_no_default.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.4 (R011).
********************************************************************************
*/

/* R011 non-compliant: switch has no default label. */
static int classify(int x);                 //@ R207 R207
static int classify(int x)                  //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R011
    {
        case 0:  r = 10; break;
        case 1:  r = 20; break;
    }
    return r;
}
