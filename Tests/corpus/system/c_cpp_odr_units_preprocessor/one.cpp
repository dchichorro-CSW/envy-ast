/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_preprocessor.
********************************************************************************
*/

#include "inc/counter.hpp"
#include "inc/shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        std::int32_t count = first_slot;
        Cell         cell{};

        cell.tag = here();

        return counted(&count) + cell.tag + ((origin()[0] == 'c') ? 1 : 0) +
               ((built_for()[0] == 'b') ? 1 : 0);
    }
} // namespace corpus
