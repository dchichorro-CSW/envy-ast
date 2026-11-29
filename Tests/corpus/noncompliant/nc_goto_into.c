/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_into.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant: goto jumps forward INTO a nested block. */
static int process(int x);                  //@ R207 R207
static int process(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    goto inside; //@ R002 R004
    {
inside:
        r = x;
    }
    return r;
}
