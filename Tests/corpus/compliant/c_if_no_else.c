/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_if_no_else.c
* Description: Compliant case for MISRA C:2025 Rule 15.7 (R007).
********************************************************************************
*/

/* R007 compliant, guard: a plain if with no else-if is not a chain. */
static int abs_low(int x);                  //@ R207 R207
static int abs_low(int x)                   //@ R207 R207
{
    int r = x;                              //@ R207
    if (x < 0)
    {
        r = -x;
    }
    return r;
}
