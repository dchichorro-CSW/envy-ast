/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_macro_two_definitions.
********************************************************************************
*/

/* Neither of the first two objects is used: Rule 2.8 for each, at the one place both
   are written. Of the second two, b.c uses the first: Rule 2.8 for the other. */
#include "pair.h"

DECLARE_PAIR( g_first, g_second )                 //@ R088
DEFINE_PAIR( g_first, g_second )                  //@ R058 R058

DECLARE_PAIR( g_used_first, g_used_second )       //@ R088
DEFINE_PAIR( g_used_first, g_used_second )        //@ R058

int32_t entry_a( void );                          //@ R088
int32_t entry_a( void )
{
    return g_used_first;
}
