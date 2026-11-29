/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_implicit_type.c
* Description: Compliant case for MISRA C:2025 Rule 8.1 (R082).
********************************************************************************
*/

/* R082 (8.1) compliant: every declaration states its type.

   The last two are the shapes that must stay silent for the rule to be sound rather than
   merely quiet. A declaration the compiler synthesised — a builtin, or the type behind a
   library typedef — was not written by this code and has no type location of its own, so
   an implementation that leans on either must not be reported. And a type reached through
   a typedef is written just as much as one spelled out. */

#include <stddef.h>
#include <stdint.h>

typedef uint32_t counter_t;

static int32_t   s_count = 0;
static counter_t s_rate  = 3U;

static int32_t compute(void);
static int32_t compute(void)
{
    return s_count + (int32_t)s_rate;
}

static counter_t through_a_typedef(counter_t value);
static counter_t through_a_typedef(counter_t value)
{
    return value + s_rate;
}

static void* nothing(size_t size);
static void* nothing(size_t size)
{
    (void)size;

    return NULL;
}
