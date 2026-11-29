/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: second.c
* Description: Source file of the whole-program case nc_recursion_three_units.
********************************************************************************
*/

#include "chain.h"

uint32_t chain_second(uint32_t n)        //@ R016
{
    return (n == 0U) ? 0U : chain_third(n - 1U);
}
