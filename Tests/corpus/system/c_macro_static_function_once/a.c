/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case c_macro_static_function_once.
********************************************************************************
*/

#include "handler.h"

HANDLER( next_value )

int32_t entry_a( int32_t x );                     //@ R088
int32_t entry_a( int32_t x )
{
    return next_value( x );
}
