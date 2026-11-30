/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: back.c
* Description: Source file of the whole-program case c_recursion_static_helpers.
********************************************************************************
*/

#include "api.h"

static uint32_t helper(uint32_t n);
static uint32_t helper(uint32_t n)
{
    return api_front(n);
}

uint32_t api_back(uint32_t n)
{
    return helper(n);
}
