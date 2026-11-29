/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_falloff_ifelse.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 non-compliant: neither branch returns, so control reaches the end. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)   //@ R018 R207 R207
{
    int r = 0;                              //@ R207
    if (x > 0)
    {
        r = 1;
    }
    else
    {
        r = 2;
    }
}
