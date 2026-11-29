/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: leaf.c
* Description: Source file of the whole-program case nc_recursion_cross_unit.
********************************************************************************
*/

#include "recursion.h"

uint32_t walk_leaf(uint32_t depth)       //@ R016
{
    return (depth == 0U) ? 1U : walk_tree(depth - 1U);
}
