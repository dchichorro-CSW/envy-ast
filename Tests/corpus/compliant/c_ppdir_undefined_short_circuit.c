/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_undefined_short_circuit.c
* Description: Compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 compliant: an identifier that is not defined, written where the controlling
   expression never evaluates it.

   The rule is about the silent zero an undefined identifier is evaluated to, so an
   operand '&&', '||' or '?:' leaves unevaluated is outside it, and so is the operand of
   a feature-test operator, even through a macro that wraps one, and an #elif after a
   branch already taken. The token layer reported every one of these until 2026-10-16;
   SQLite, musl and Dear ImGui carried eight such findings between them. */
#include <stdint.h>

#define SC_HAS(x) __has_feature(x)

#if 0 && SC_NEVER_ASKED
#endif

#if 1 || SC_NEVER_ASKED
#endif

#if 0 ? SC_NEVER_ASKED : 1
#endif

#if defined(SC_ABSENT) && (SC_ABSENT > 2)
#endif

#if SC_HAS(c_atomic) || 1
#endif

#if 1
#elif SC_NEVER_ASKED
#endif

static int32_t short_circuit(void);
static int32_t short_circuit(void)
{
    return 0;
}
