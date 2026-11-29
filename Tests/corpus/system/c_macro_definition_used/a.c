/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_macro_definition_used.
********************************************************************************
*/

#include "counter.h"

DEFINE_COUNTER( g_macro_shared )                  //@ R088

int32_t entry_a( void );                          //@ R088
int32_t entry_a( void )
{
    return g_macro_shared;
}
