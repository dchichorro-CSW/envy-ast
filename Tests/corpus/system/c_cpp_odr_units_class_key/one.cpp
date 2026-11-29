/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_class_key.
********************************************************************************
*/

#include "fwd.hpp"
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        Node         node{ 1 };
        const Holder holder{ &node, 2 };
        const Pair   pair{};
        const Branch branch{};

        return value_of(holder) + pair.nodes[0].value + branch.depth;
    }
} // namespace corpus
