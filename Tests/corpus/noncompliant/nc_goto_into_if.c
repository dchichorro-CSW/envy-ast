/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_into_if.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant: goto jumps forward into an if block. */
static int guard(int x);                    //@ R207 R207
static int guard(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    goto target; //@ R002 R004
    if (x > 0)   //@ R051
    {
target:
        r = 1;
    }
    return r;
}
