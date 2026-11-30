/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_param_compound.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.8 (R021).
********************************************************************************
*/

/* R021 non-compliant: a parameter is modified with a compound assignment. */
static int scale2(int x);                   //@ R207 R207
static int scale2(int x)                    //@ R207 R207
{
    x += 5; //@ R021
    return x;
}
