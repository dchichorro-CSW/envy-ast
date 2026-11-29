/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case nc_cpp_odr_anonymous_members.
********************************************************************************
*/

#include "two.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        Cell   cell{};
        Span   span{};
        Ranges ranges{};
        Level  level{};

        cell.tag = 1;

        return cell.tag + static_cast<std::int32_t>(span.bounds.high) + ranges.entries[1].last +
               static_cast<std::int32_t>(level.grade);
    }
} // namespace corpus
