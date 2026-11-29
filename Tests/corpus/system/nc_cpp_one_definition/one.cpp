/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_one_definition.
********************************************************************************
*/

#include "one.hpp"

namespace corpus
{
    std::int32_t helper()
    {
        return 1;
    }

    std::int32_t use_one()
    {
        const Sample taken{ 1, 2 };

        return taken.first + shared + helper();
    }
} // namespace corpus
