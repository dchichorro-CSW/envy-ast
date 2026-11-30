/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_numeric_template_units.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one(std::int16_t s16, std::uint8_t u8)
    {
        return static_cast<std::int32_t>(narrowed(s16)) + doubled(u8);
    }
} // namespace corpus
