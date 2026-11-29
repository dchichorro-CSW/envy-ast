/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_float_counter_incr.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 non-compliant: a float loop counter updated with ++. */
static void iterate(void);
static void iterate(void)
{
    float f;
    for (f = 0.0f; f < 10.0f; f++)   //@ R027
    {
    }
}
