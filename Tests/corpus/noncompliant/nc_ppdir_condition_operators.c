/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_condition_operators.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.8 (R142).
********************************************************************************
*/

/* R142 non-compliant: controlling expressions that come out as something other than 0
   or 1 through an operator. Until 2026-10-16 only a condition that reduced to one
   integer constant was evaluated, so every one of these was passed over. */
#include <stdint.h>

#define CO_MASK 0x0CU
#define CO_ON   1

#if CO_MASK & 4U                                        //@ R142
#endif

#if defined(CO_ON) + defined(CO_MASK)                   //@ R142
#endif

#if -1                                                  //@ R142
#endif

#if ~0                                                  //@ R142
#endif

#if CO_ON ? 2 : 0                                       //@ R142
#endif

#if 'A'                                                 //@ R142
#endif

#if (3 * 2) - 4                                         //@ R142
#endif

static int32_t operators(void);
static int32_t operators(void)
{
    return CO_ON;
}
