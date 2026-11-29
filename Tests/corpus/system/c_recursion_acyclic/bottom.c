/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: bottom.c
* Description: Source file of the whole-program case c_recursion_acyclic.
********************************************************************************
*/

#include "graph.h"

uint32_t graph_left(uint32_t n)
{
    return graph_leaf(n) + 1U;
}

uint32_t graph_right(uint32_t n)
{
    return graph_leaf(n) + 2U;
}
