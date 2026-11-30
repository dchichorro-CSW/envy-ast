/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_param_increment.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.8 (R021).
********************************************************************************
*/

/* R021 non-compliant: a parameter is incremented. */
static int bump(int x);                     //@ R207 R207
static int bump(int x)                      //@ R207 R207
{
    x++; //@ R021
    return x;
}
