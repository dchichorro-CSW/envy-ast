/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_falloff_novalue.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 non-compliant: a non-void function with no return statement. */
static int compute(int x);                  //@ R207 R207
static int compute(int x)   //@ R018 R207 R207
{
    int y = x + 1;                          //@ R207 R058
}
