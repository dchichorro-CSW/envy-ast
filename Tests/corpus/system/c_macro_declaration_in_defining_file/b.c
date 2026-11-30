/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_macro_declaration_in_defining_file.
********************************************************************************
*/

#include "pair_api.h"

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_pair_first - g_pair_second;
}
