/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_macro_two_definitions.
********************************************************************************
*/

/* Uses the first of a.c's second pair only, and declares both. */
#include "pair.h"

DECLARE_PAIR( g_used_first, g_used_second )       //@ R088

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_used_first + 1;
}
