/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case nc_cpp_numeric_template_units.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two(std::uint32_t u32, std::uint16_t u16)
    {
        return static_cast<std::int32_t>(narrowed(u32)) + doubled(u16);
    }
} // namespace corpus
