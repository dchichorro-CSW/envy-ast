/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_stacked_one_clause.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.6 (R013).
********************************************************************************
*/

/* R013 non-compliant: stacked case labels form a single clause (no default). */
static int stacked(int x);                  //@ R207 R207
static int stacked(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R011 R013
    {
        case 1:
        case 2:  r = 1; break;
    }
    return r;
}
