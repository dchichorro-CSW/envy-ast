/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_funcptr_addr.c
* Description: Compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 compliant: a function's address is taken explicitly with '&'. */
typedef void (*fp_t)(void);
static void worker(void);
static void worker(void) {}
static void wire(void);
static void wire(void)
{
    fp_t p = &worker;
    p();
}
