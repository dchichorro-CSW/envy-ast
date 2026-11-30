/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case nc_macro_static_function_twice.
********************************************************************************
*/

/* A second function of internal linkage named 'next_value': Rule 5.9, at the reuse. */
#include "handler.h"

HANDLER( next_value )                             //@ R071

int32_t entry_b( int32_t x );                  //@ R088
int32_t entry_b( int32_t x )
{
    return next_value( x );
}
