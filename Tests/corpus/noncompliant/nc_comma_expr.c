/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comma_expr.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.3 (R045).
********************************************************************************
*/

/* R045 non-compliant: the comma operator sequences two expressions, discarding
   the first. */
static void log_event(void);

static int pick(int b);                     //@ R207 R207
static int pick(int b)                      //@ R207 R207
{
    return (log_event(), b);   //@ R045
}
