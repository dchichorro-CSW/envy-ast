/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_condition_operators.c
* Description: Compliant case for MISRA C:2025 Rule 20.8 (R142).
********************************************************************************
*/

/* R142 compliant: controlling expressions built with operators that come out as 0 or 1.

   The last two hold what the evaluation must get right to stay silent: the right
   operand of '&&' and '||' is not evaluated when the left one settles the result, so a
   division by zero there is no error and the value is the left operand's. */
#include <stdint.h>

#define CO_MASK 0x0CU
#define CO_ON   1

#if (CO_MASK & 4U) == 4U
#endif

#if (defined(CO_ON) + defined(CO_MASK)) == 2
#endif

#if -1 < 0
#endif

#if !0
#endif

#if CO_ON ? 1 : 0
#endif

#if (CO_MASK >> 2) & 1U
#endif

#if 0 && (1 / 0)
#endif

#if 1 || (1 / 0)
#endif

static int32_t operators(void);
static int32_t operators(void)
{
    return CO_ON;
}
