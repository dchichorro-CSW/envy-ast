/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: top.c
* Description: Source file of the whole-program case c_recursion_acyclic.
********************************************************************************
*/

#include "graph.h"

uint32_t graph_top(uint32_t n)
{
    return graph_left(n) + graph_right(n);
}

uint32_t graph_leaf(uint32_t n)
{
    return n;
}
