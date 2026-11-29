/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_macro_declaration_and_definition.
********************************************************************************
*/

/* The second definition of 'g_macro_twice', written out by hand. */
#include <stdint.h>

extern int32_t g_macro_twice;                     //@ R088
int32_t        g_macro_twice = 1;

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_macro_twice;
}
