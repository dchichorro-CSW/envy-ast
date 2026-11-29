/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_funcptr_arg.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 non-compliant: a function name passed as an argument without '&'. */
typedef void (*fp_t)(void);
static void handler(void);
static void handler(void) {}
static void install(fp_t cb);
static void install(fp_t cb) {}   //@ R057
static void run(void);
static void run(void)
{
    install(handler);  //@ R025
}
