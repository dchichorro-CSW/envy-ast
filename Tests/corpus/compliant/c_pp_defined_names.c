/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_defined_names.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant: names that contain the word, and the operator used as an operator. */
#include <stdint.h>

#define DEFINED_LIMIT 4
#define LIMIT_DEFINED 1

#if defined(DEFINED_LIMIT) && defined LIMIT_DEFINED
#endif

#ifdef DEFINED_LIMIT
#endif

static int32_t defined_names(void);
static int32_t defined_names(void)
{
    return DEFINED_LIMIT + LIMIT_DEFINED;
}
