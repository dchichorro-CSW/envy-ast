/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_pp_reserved_shared_header.
********************************************************************************
*/

/* The second unit reading the same header. */
#include "reserved_shared.h"

static int32_t reserved_shared_b(void);
static int32_t reserved_shared_b(void)
{
    return (int32_t)SHARED_RESERVED_VALUE;
}
