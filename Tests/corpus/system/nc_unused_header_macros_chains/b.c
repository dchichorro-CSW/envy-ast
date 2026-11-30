/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_unused_header_macros_chains.
********************************************************************************
*/

/* The second unit, which uses chain.h's other macro and nothing more. */
#include "chain.h"

static int32_t chains_b(void);
static int32_t chains_b(void)
{
    return (int32_t)CHAIN_USED;
}
