/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: first.c
* Description: Source file of the whole-program case nc_recursion_three_units.
********************************************************************************
*/

#include "chain.h"

uint32_t chain_first(uint32_t n)         //@ R016
{
    return (n == 0U) ? 0U : chain_second(n - 1U);
}

uint32_t chain_entry(uint32_t n)
{
    return chain_first(n);
}
