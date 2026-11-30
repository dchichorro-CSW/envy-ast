/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_system_macro.c
* Description: Compliant case for MISRA C:2025 Rules 9.2, 9.3 and 9.4 (R090, R091, R092).
********************************************************************************
*/

/* R090, R091 and R092 (9.2, 9.3, 9.4) compliant: each initializer list here is spelled
   by a system header's macro, so its shape is the library's rather than the project's,
   though the declaration that expands it is on these lines. R091 counting every array
   sub-object made the partly filled lock reachable; the table and the pair were reached
   before. The same lists written in the project are reported (nc_init_partial_subobjects,
   nc_init_duplicate, nc_init_braces). */
#include <stdint.h>
#include "c_init_system_macro.h"

static struct vlock g_lock  = VLOCK_INIT;
static struct vtab  g_table = VTABLE_INIT;
static struct vpair g_pair  = VPAIR_INIT;

static int32_t sum(void);
static int32_t sum(void)
{
    const struct vtab copy = VTABLE_LITERAL;

    return (int32_t)g_lock.spins[0] + (int32_t)g_table.n + (int32_t)g_pair.c + (int32_t)copy.n;
}
