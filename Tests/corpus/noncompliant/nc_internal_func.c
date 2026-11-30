/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_internal_func.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.8 (R036).
********************************************************************************
*/

/* R036 non-compliant: 'helper' has internal linkage (from the static
   declaration), but its definition omits static. */
static int helper(void);                    //@ R207

int helper(void)   //@ R036 R207
{
    return 1;
}

static int run(void);                       //@ R207
static int run(void)                        //@ R207
{
    return helper();
}
