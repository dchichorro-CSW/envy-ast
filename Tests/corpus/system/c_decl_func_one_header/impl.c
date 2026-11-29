/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: impl.c
* Description: Source file of the whole-program case c_decl_func_one_header.
********************************************************************************
*/

#include "api.h"

int process(int x)   //@ R207 R207
{
    return x + 1;
}
