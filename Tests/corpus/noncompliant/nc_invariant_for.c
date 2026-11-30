/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_for.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant: a for whose condition is always false. */
static void dead_for(void);
static void dead_for(void)
{
    int i;                                  //@ R207
    for (i = 0; 2 < 1; i = i + 1)   //@ R029 R051
    {
    }
}
