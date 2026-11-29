#include "recursion.h"

uint32_t walk_leaf(uint32_t depth)       //@ R016
{
    return (depth == 0U) ? 1U : walk_tree(depth - 1U);
}
