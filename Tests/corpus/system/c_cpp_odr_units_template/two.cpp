/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_template.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int64_t use_two()
    {
        const Slot<std::int64_t> slot{ 5 };

        return larger(slot.twice(), static_cast<std::int64_t>(7));
    }
} // namespace corpus
