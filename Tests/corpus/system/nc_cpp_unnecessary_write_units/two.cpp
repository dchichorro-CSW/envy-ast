/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case nc_cpp_unnecessary_write_units.
********************************************************************************
*/

#include <string>

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two(bool choose)
    {
        const std::string word = pick<std::string>("left", "right", choose);
        return pick<std::int32_t>(4, 5, choose) + refreshed(6) +
               static_cast<std::int32_t>(word.size());
    }
} // namespace corpus
