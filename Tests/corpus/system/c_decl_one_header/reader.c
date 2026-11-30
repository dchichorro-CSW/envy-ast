/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: reader.c
* Description: Source file of the whole-program case c_decl_one_header.
********************************************************************************
*/

#include "shared.h"

int read_val(void);   //@ R088 R207

int read_val(void)   //@ R207
{
    return val;
}
