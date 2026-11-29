/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_recursion_fact.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.2 (R016).
********************************************************************************
*/

/* R016 non-compliant: a function that calls itself (direct recursion). */
static int factorial(int n);                //@ R207 R207
static int factorial(int n) //@ R016 R207 R207
{
    int r = 1;                              //@ R207
    if (n > 1)
    {
        r = n * factorial(n - 1);
    }
    return r;
}
