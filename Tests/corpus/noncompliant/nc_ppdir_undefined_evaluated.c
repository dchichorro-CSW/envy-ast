/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_undefined_evaluated.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.9 (R143).
********************************************************************************
*/

/* R143 non-compliant: an identifier the controlling expression EVALUATES while it is
   not defined, as the compiler's own evaluation finds it.

   The first three the token layer, which judged the condition as written, could not
   see: an identifier a macro brings into the condition -- after another operand, before
   one, and at the end of a chain of macros -- is reported at the macro, which is where
   the directive names it. The others are the operands '&&', '||' and '?:' leave live. */
#include <stdint.h>

#define EV_LIVE      1
#define EV_COMPOSITE (EV_LIVE && EV_HIDDEN)
#define EV_EITHER    (EV_ALPHA || EV_LIVE)
#define EV_CHAIN     EV_INNER
#define EV_INNER     EV_LEAF

#if EV_COMPOSITE                                        //@ R143
#endif

#if EV_EITHER                                           //@ R143
#endif

#if EV_CHAIN                                            //@ R143
#endif

#if EV_LIVE && EV_SECOND                                //@ R143
#endif

#if 0 || EV_THIRD                                       //@ R143
#endif

#if EV_LIVE ? EV_FOURTH : 0                             //@ R143
#endif

static int32_t evaluated(void);
static int32_t evaluated(void)
{
    return EV_LIVE;
}
