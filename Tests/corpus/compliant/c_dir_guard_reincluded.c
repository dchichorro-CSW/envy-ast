/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dir_guard_reincluded.c
* Description: Compliant case for MISRA C:2025 Dir 4.10 (R210).
********************************************************************************
*/

/* R210 (Dir 4.10) compliant: a guarded header included twice -- the second time its own
   guard is what skips it, which is the guard working -- and a header whose own guard is
   distinct but which tests, inside it, a macro another header defined. Neither is a
   guard another file took. */
#include "ppdir/pp_c_inner.h"
#include "ppdir/pp_c_inner.h"
#include "ppdir/pp_c_feature.h"

static Inner doubled(Inner value);
static Inner doubled(Inner value)
{
    return value + value + FEATURE_EXTRA;
}
