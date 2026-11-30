/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_unused_header_macros_chains.
********************************************************************************
*/

/* R055 (2.5) non-compliant over the program's headers (the directive below asks for it,
   as --unused-header-macros does): macros that only other unused macros name. chain.h's
   CHAIN_INNER is named in CHAIN_OUTER's replacement list, and nothing expands
   CHAIN_OUTER, so neither is ever expanded; and guard.h's guard is misspelt -- the name
   its #define writes is not the name its #ifndef tests, so the #define is never tested. */
//@unused-header-macros
#include "chain.h"
#include "guard.h"

static int32_t chains_a(void);
static int32_t chains_a(void)
{
    return 0;
}
