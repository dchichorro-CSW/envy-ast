/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_macro_definition_used.
********************************************************************************
*/

#include "shared.h"

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_macro_shared + 1;
}
