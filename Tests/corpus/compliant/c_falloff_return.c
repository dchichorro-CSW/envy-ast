/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_falloff_return.c
* Description: Compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 compliant: every path returns a value. */
static int doubled(int x);                  //@ R207 R207
static int doubled(int x)                   //@ R207 R207
{
    return x * 2;
}
