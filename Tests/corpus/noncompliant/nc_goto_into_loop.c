/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_into_loop.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant: goto jumps forward into a loop body. */
static int run(int n);                      //@ R207 R207
static int run(int n)                       //@ R207 R207
{
    int s = 0;                              //@ R207
    goto inside; //@ R002 R004
    while (n > 0)
    {
inside:
        s = s + n;
        n = n - 1; //@ R021
    }
    return s;
}
