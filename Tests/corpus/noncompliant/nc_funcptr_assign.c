/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_funcptr_assign.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 non-compliant: a function name assigned to a pointer without '&'. */
typedef void (*fp_t)(void);
static void target(void);
static void target(void) {}
static void setup(void);
static void setup(void)
{
    fp_t p = target;  //@ R025
    p();
}
