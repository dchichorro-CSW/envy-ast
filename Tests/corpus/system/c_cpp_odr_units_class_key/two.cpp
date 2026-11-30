/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_class_key.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        Node         node{ 3 };
        const Holder holder{ &node, 4 };
        const Pair   pair{};
        const Branch branch{};

        return value_of(holder) + pair.nodes[1].value + branch.depth;
    }
} // namespace corpus
