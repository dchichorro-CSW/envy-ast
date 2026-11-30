/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_else.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 non-compliant: the body of an 'else' must be a brace-enclosed block. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)   //@ R207 R207
{
    if (x > 0)
    {
        return 1;
    }
    else return 2; //@ R001
}
