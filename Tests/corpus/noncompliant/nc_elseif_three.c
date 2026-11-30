/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_elseif_three.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.7 (R007).
********************************************************************************
*/

/* R007 non-compliant: a longer else-if chain, still no terminating else. */
static int band(int x);                     //@ R207 R207
static int band(int x)                      //@ R207 R207
{
    int b = 0;                              //@ R207
    if (x < 10) //@ R007
    {
        b = 1;
    }
    else if (x < 20)
    {
        b = 2;
    }
    else if (x < 30)
    {
        b = 3;
    }
    return b;
}
