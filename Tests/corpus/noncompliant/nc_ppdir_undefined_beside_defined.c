/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_undefined_beside_defined.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 non-compliant: an undefined identifier evaluated beside one that is #define'd
   but left unreplaced -- a function-like macro without its argument list, a macro
   that names itself, a pair that name each other. Only the undefined one is the
   rule's, so each line carries one finding, never two: the defined identifier's
   warning from the compiler is passed over (c_ppdir_defined_unexpanded.c). */
#include <stdint.h>

#define DB_FUNCTION(x) ((x) + 1)
#define DB_SELF DB_SELF
#define DB_PING DB_PONG
#define DB_PONG DB_PING

#if DB_FUNCTION || DB_MISSING_ONE                       //@ R143
#endif

#if DB_SELF + DB_MISSING_TWO                            //@ R143
#endif

#if DB_PING == DB_MISSING_THREE                         //@ R143
#endif

static int32_t undefined_beside_defined(void);
static int32_t undefined_beside_defined(void)
{
    return DB_FUNCTION(0);
}
