/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: size.c
* Description: Source file of the whole-program case nc_union_defined_nowhere.
********************************************************************************
*/

#include <stddef.h>

#include "token.h"

int32_t token_size(void)
{
    const union token* nothing = NULL;        //@ R133

    return token_count(nothing);
}
