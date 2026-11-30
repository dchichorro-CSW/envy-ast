/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_if.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 non-compliant: the body of an 'if' must be a brace-enclosed block. */
static int check(int x);                    //@ R207 R207
static int check(int x)   //@ R207 R207
{
    if (x > 0) return 1; //@ R001
    return 0;
}
