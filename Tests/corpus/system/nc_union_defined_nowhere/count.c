/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: count.c
* Description: Source file of the whole-program case nc_union_defined_nowhere.
********************************************************************************
*/

#include <stddef.h>

#include "token.h"

union other                                   //@ R133
{
    int32_t integer;
    float   real;
};

int32_t token_count(const union token* value) //@ R133
{
    union other scratch = { 0 };

    scratch.integer = (value != NULL) ? 1 : 0;

    return scratch.integer;
}
