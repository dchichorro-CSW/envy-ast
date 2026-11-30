/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dir_include_guard.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.10 (R210).
********************************************************************************
*/

/* R210 non-compliant: the included header takes no precaution against being
   included more than once, which Dir 4.10 requires. The finding is reported at the
   include directive, so it lands in the file being analysed. */
#include "ppdir/pp_unguarded.h"   //@ R210

static Unguarded doubled(Unguarded value);
static Unguarded doubled(Unguarded value)
{
    return value + value;
}
