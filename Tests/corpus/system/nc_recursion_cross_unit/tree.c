#include "recursion.h"

uint32_t walk_tree(uint32_t depth)       //@ R016
{
    return (depth == 0U) ? 0U : walk_leaf(depth - 1U);
}
