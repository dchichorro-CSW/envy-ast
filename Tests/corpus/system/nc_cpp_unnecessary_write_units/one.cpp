/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_unnecessary_write_units.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one(bool choose)
    {
        return pick<std::int32_t>(1, 2, choose) + refreshed(3);
    }
} // namespace corpus
