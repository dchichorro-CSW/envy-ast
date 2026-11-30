/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: front.c
* Description: Source file of the whole-program case c_recursion_static_helpers.
********************************************************************************
*/

#include "api.h"

static uint32_t helper(uint32_t n);   //@ R071
static uint32_t helper(uint32_t n)    //@ R071
{
    return n + 1U;
}

uint32_t api_front(uint32_t n)
{
    return helper(n);
}
