/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_restrict_return.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 non-compliant: a function whose return type carries the restrict qualifier. */
#include "nc_restrict_return.h"

static int *restrict pool_base(void);   //@ R031 R207
static int *restrict pool_base(void)   //@ R031 R207
{
    return g_pool;
}
