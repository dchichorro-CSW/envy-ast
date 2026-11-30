/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_funcptr_param.c
* Description: Compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 compliant: a callback parameter is invoked, not a bare function name. */
typedef void (*fp_t)(void);
static void invoke(fp_t cb);
static void invoke(fp_t cb)
{
    cb();
}
