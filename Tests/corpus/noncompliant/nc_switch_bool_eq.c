/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_bool_eq.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.7 (R014).
********************************************************************************
*/

/* R014 non-compliant: switch on a comparison (essentially Boolean). */
static int is_zero(int x);                  //@ R207 R207
static int is_zero(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x == 0) //@ R014
    {
        case 0:  r = 10; break;
        default: r = 20; break;
    }
    return r;
}
