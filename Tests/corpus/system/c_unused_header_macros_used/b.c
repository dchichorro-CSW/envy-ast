/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_unused_header_macros_used.
********************************************************************************
*/

/* The second unit, which uses what a.c leaves -- by expansion and by #ifdef -- and
   tests other.h's macro by name without including other.h. */
#include "cfg.h"

#ifdef CFG_TESTED_IFDEF
static int32_t c_uhm_b(void);
static int32_t c_uhm_b(void)
{
    return (int32_t)CFG_EXPANDED_IN_B;
}
#endif

#ifdef OTHER_TESTED_IN_B
static int32_t c_uhm_b_other(void);
static int32_t c_uhm_b_other(void)
{
    return 1;
}
#endif
