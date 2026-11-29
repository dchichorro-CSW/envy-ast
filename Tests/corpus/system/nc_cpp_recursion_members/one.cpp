/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_recursion_members.
********************************************************************************
*/

#include "walker.hpp"

namespace corpus
{
    std::int32_t Walker::down(std::int32_t depth)      //@ R368
    {
        return (depth == 0) ? 0 : up(depth - 1);
    }

    std::int32_t visit_node(std::int32_t depth)        //@ R368
    {
        return (depth == 0) ? 0 : visit_edge(depth - 1);
    }
} // namespace corpus
