/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_call_other.c
* Description: Compliant case for MISRA C:2025 Rule 17.2 (R016).
********************************************************************************
*/

/* R016 compliant: a function calls a different function, not itself. */
static int helper1(int x)                   //@ R207 R207
{
    return x + 1;
}
static int use_helper(int x);               //@ R207 R207
static int use_helper(int x)                //@ R207 R207
{
    int r = helper1(x);                     //@ R207
    return r;
}
