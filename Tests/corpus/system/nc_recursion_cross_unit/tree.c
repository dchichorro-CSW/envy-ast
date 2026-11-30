/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: tree.c
* Description: Source file of the whole-program case nc_recursion_cross_unit.
********************************************************************************
*/

#include "recursion.h"

uint32_t walk_tree(uint32_t depth)       //@ R016
{
    return (depth == 0U) ? 0U : walk_leaf(depth - 1U);
}
