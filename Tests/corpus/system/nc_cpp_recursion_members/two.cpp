/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case nc_cpp_recursion_members.
********************************************************************************
*/

#include "walker.hpp"

namespace corpus
{
    std::int32_t Walker::up(std::int32_t depth)        //@ R368
    {
        return (depth == 0) ? 1 : down(depth - 1);
    }

    std::int32_t visit_edge(std::int32_t depth)        //@ R368
    {
        return (depth == 0) ? 1 : visit_node(depth - 1);
    }
} // namespace corpus
