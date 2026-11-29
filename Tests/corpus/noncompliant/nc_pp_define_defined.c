/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_define_defined.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 non-compliant: the operator that tests whether a macro is defined, defined or
   undefined itself. The compiler refuses all three directives, so no macro callback
   ever saw one and the name test on the preprocessor layer could not be reached; the
   refusal is where the attempt is visible, and it is read there since 2026-10-16. */
#include <stdint.h>

#define defined                                         //@ R149
#undef defined                                          //@ R149
#define defined(x) (x)                                  //@ R149

static int32_t define_defined(void);
static int32_t define_defined(void)
{
    return 0;
}
