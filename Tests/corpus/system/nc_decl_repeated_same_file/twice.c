/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: twice.c
* Description: Source file of the whole-program case nc_decl_repeated_same_file.
********************************************************************************
*/

#include "twice.h"

int32_t g_twice = 1;

int32_t twice_function(int32_t value)
{
    return value + g_twice;
}
