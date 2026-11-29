/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_internal_func_static.c
* Description: Compliant case for MISRA C:2025 Rule 8.8 (R036).
********************************************************************************
*/

/* R036 compliant: both the declaration and the definition use static. */
static int helper(void);                    //@ R207

static int helper(void)                     //@ R207
{
    return 1;
}

static int run(void);                       //@ R207
static int run(void)                        //@ R207
{
    return helper();
}
