/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_own_time_header.c
* Description: Compliant case for MISRA C:2025 Rule 21.10 (R157).
********************************************************************************
*/

/* R157 compliant: a project's own header that happens to be called time.h is not
   the standard header Rule 21.10 forbids — the directive has to resolve to a
   system header for the rule to apply. */
#include "time.h"

static Ticks doubled(Ticks value);
static Ticks doubled(Ticks value)
{
    return value + value;
}
