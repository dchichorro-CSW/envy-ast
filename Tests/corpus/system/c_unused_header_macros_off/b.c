/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_unused_header_macros_off.
********************************************************************************
*/

/* The second unit. */
#include "unused.h"

#define B_MAIN_USED 2U

static int32_t c_uhm_off_b(void);
static int32_t c_uhm_off_b(void)
{
    return (int32_t)B_MAIN_USED;
}
