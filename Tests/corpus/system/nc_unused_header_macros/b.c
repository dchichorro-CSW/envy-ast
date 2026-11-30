/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_unused_header_macros.
********************************************************************************
*/

/* The second unit: it uses one of shared.h's macros, removes another, and names a third
   only where the preprocessor excludes the code, which uses nothing. */
#include "shared.h"

#if 0
static const uint32_t never_compiled = SHARED_ONLY_EXCLUDED;
#endif

#undef SHARED_REMOVED_BY_B                              //@ R139

static int32_t nc_uhm_b(void);
static int32_t nc_uhm_b(void)
{
    return (int32_t)SHARED_USED_BY_B;
}
