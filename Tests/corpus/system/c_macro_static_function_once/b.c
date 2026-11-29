/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.c
* Description: Source file of the whole-program case c_macro_static_function_once.
********************************************************************************
*/

#include "handler.h"

int32_t entry_b( int32_t x );                     //@ R088
int32_t entry_b( int32_t x )
{
    return x - 1;
}
