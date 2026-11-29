/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_variant_cond.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 compliant: the condition depends on a variable, so it is not invariant. */
static int sign(int n);                     //@ R207 R207
static int sign(int n)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    if (n > 0)
    {
        r = 1;
    }
    return r;
}
