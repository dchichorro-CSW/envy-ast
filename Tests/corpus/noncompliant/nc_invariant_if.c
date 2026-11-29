/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_if.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant: an if whose condition is always true (uses a comparison so
   it is essentially Boolean and does not also trip R030). */
static int always_true(void);               //@ R207
static int always_true(void)                //@ R207
{
    int r = 0;                              //@ R207
    if (1 == 1)   //@ R029
    {
        r = 1;
    }
    return r;
}
