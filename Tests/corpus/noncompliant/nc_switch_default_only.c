/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_default_only.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.6 (R013).
********************************************************************************
*/

/* R013 non-compliant: a switch with only a default clause. */
static int passthrough(int x);              //@ R207 R207
static int passthrough(int x)               //@ R207 R207
{
    int r = x;                              //@ R207
    switch (x) //@ R013
    {
        default: r = 0; break;
    }
    return r;
}
