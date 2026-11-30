/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_odr_units_template.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Window<std::int32_t> window{ 1, 2 };

        return scaled(window.first) + static_cast<std::int32_t>(window.extent);
    }
} // namespace corpus
