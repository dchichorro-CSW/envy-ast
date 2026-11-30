/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_preprocessor.
********************************************************************************
*/

#include "./inc/../inc/shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        std::int32_t count = 0;
        Cell         cell{};

        cell.tag = here();

        return counted(&count) + cell.tag + ((origin()[0] == 'c') ? 1 : 0) +
               ((built_for()[0] == 'b') ? 1 : 0);
    }
} // namespace corpus
