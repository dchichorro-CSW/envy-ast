/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_undef_in_header.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.5 (R055).
********************************************************************************
*/

/* R055 (2.5) non-compliant beside a header's #undef: the header removes names of its
   own, and the three defined here are expanded, tested and removed by nothing. */
#include <stdint.h>

#define LEFT_LIMIT 4                  //@ R055
#define LEFT_SCALE( x ) ( ( x ) * 2 ) //@ R055
#define LEFT_FLAG                     //@ R055

#include "nc_macro_undef_in_header.h"

static int32_t unused_macros(void);
static int32_t unused_macros(void)
{
    return 0;
}
