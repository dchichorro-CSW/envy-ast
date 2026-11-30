/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant: a floating-point loop counter (plain assignment update). */
static double sum_steps(void);
static double sum_steps(void)
{
    double total = 0.0;
    double f;
    for (f = 0.0; f < 1.0; f = f + 0.1)   //@ R027
    {
        total = total + f;
    }
    return total;
}
