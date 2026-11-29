/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comma_arg.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.3 (R045).
********************************************************************************
*/

/* R045 non-compliant: a comma operator inside a function argument (the separating
   comma between arguments is not the comma operator and is not flagged). */
static void prepare(void);
static int use_two(int a, int b);           //@ R207 R207 R207

static int caller(void);                    //@ R207
static int caller(void)                     //@ R207
{
    return use_two((prepare(), 2), 3);   //@ R045
}
