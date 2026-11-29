/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_compound.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant: a double loop counter updated with a compound assign. */
static int power_steps(void);               //@ R207
static int power_steps(void)                //@ R207
{
    int n = 0;                              //@ R207
    double d;
    for (d = 1.0; d < 100.0; d *= 2.0)   //@ R027
    {
        n = n + 1;
    }
    return n;
}
