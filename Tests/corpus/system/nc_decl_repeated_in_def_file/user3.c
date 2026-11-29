/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user3.c
* Description: Source file of the whole-program case nc_decl_repeated_in_def_file.
********************************************************************************
*/

#include "api3.h"

int32_t run3(void);   //@ R088

int32_t run3(void)
{
    return calc3(2) + g_count3;
}
