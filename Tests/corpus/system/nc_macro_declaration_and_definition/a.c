/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_macro_declaration_and_definition.
********************************************************************************
*/

/* 'g_macro_unused' is defined here and nothing uses it: Rule 2.8. 'g_macro_twice' is
   defined here and again in b.c: Rule 8.6, reported at the first definition. */
#include "counter.h"

DEFINE_COUNTER( g_macro_unused )                  //@ R058 R088
DEFINE_COUNTER( g_macro_twice )                   //@ R040 R088

int32_t entry_a( void );                          //@ R088
int32_t entry_a( void )
{
    return g_macro_twice;
}
