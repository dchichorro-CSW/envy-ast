/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_bool_and.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.7 (R014).
********************************************************************************
*/

/* R014 non-compliant: switch on a logical-AND (essentially Boolean). */
static int both(int a, int b);              //@ R207 R207 R207
static int both(int a, int b)               //@ R207 R207 R207
{
    int r = 0;                              //@ R207
    switch (a && b) //@ R014 R096 R096
    {
        case 0:  r = 1; break;
        default: r = 2; break;
    }
    return r;
}
