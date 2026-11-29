/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_unused_header_macros_spread.
********************************************************************************
*/

/* The second unit. */
#include "spread.h"

#if SPREAD_FOR_B
static int32_t spread_b(void);
static int32_t spread_b(void)
{
    return 1;
}
#endif
