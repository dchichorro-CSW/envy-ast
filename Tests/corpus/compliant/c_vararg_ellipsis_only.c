/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_vararg_ellipsis_only.c
* Description: Compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 compliant (Rule 17.1): a function declared with an ellipsis uses nothing <stdarg.h>
   provides, and is answered by the rules about calls rather than by this one. */
#include <stdint.h>

static uint32_t count_args(uint32_t n);
static uint32_t count_args(uint32_t n)
{
    return n;
}

static uint32_t wrapper(void);
static uint32_t wrapper(void)
{
    return count_args(2U);
}
