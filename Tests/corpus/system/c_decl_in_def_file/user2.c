/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user2.c
* Description: Source file of the whole-program case c_decl_in_def_file.
********************************************************************************
*/

#include "api2.h"

int run2(void);   //@ R088 R207

int run2(void)   //@ R207
{
    return calc(2);
}
