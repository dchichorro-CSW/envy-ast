/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_undef_in_header.c
* Description: Compliant case for MISRA C:2025 Rule 2.5 (R055).
********************************************************************************
*/

/* R055 (2.5) compliant: removing a macro counts as using it, wherever the #undef is
   written -- here in a header the file includes after defining them. Until 2026-10-17
   only an #undef in the main file was counted, and the three were reported unused. The
   #undefs are Rule 20.5's (R139), and marked there. */
#include <stdint.h>

#define LOCAL_LIMIT 4
#define LOCAL_SCALE( x ) ( ( x ) * 2 )
#define LOCAL_FLAG

#include "c_macro_undef_in_header.h"

static int32_t unused_macros_none(void);
static int32_t unused_macros_none(void)
{
    return 0;
}
