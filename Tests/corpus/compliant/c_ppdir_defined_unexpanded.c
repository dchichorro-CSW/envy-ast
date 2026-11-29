/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_defined_unexpanded.c
* Description: Compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 compliant: identifiers a controlling expression evaluates that ARE #define'd,
   although the preprocessor leaves them unreplaced -- a function-like macro written
   without its argument list, a macro that names itself, two macros that name each
   other, and a function-like macro another macro brings in. Each is taken as zero,
   which may well be a mistake, but Rule 20.9 asks only whether the identifier was
   defined before the directive is evaluated, and every one was.

   Clang's -Wundef warns of all of them, saying they are not defined; the rule is
   answered from that warning since 2026-10-16, and reported each one with that false
   message until the review of the change found it. */
#include <stdint.h>

#define DU_FUNCTION(x) ((x) + 1)
#define DU_SELF DU_SELF
#define DU_PING DU_PONG
#define DU_PONG DU_PING
#define DU_WRAPPED DU_FUNCTION

#if DU_FUNCTION
#endif

#if DU_SELF
#endif

#if DU_PING
#endif

#if DU_WRAPPED
#endif

static int32_t defined_unexpanded(void);
static int32_t defined_unexpanded(void)
{
    return DU_FUNCTION(0);
}
