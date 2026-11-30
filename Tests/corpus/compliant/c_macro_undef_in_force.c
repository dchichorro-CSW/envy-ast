/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_undef_in_force.c
* Description: Compliant case for MISRA C:2025 Rule 2.5 (R055).
********************************************************************************
*/

/* R055 (2.5) compliant: each #undef here removes a definition in force, which the
   amplification counts as using it -- one removed and never redefined, one redefined
   after its removal and expanded, and a function-like one. Where an #undef removes
   nothing it counts for nothing (nc_macro_undef_before_define.c). The #undefs are Rule
   20.5's (R139). */
#include <stdint.h>

#define FIRST_LIMIT 4
#undef FIRST_LIMIT                       //@ R139

#define SECOND_LIMIT 2
#undef SECOND_LIMIT                      //@ R139
#define SECOND_LIMIT 3

#define TWICE( x ) ( ( x ) * 2 )
#undef TWICE                             //@ R139

static int32_t limit(void);
static int32_t limit(void)
{
    return SECOND_LIMIT;
}
