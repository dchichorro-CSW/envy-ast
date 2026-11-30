/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: client.c
* Description: Source file of the whole-program case c_decl_func_one_header.
********************************************************************************
*/

#include "api.h"

int run(void);   //@ R088 R207

int run(void)   //@ R207
{
    return process(1);
}
