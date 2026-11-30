/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_alike.
********************************************************************************
*/

#define CORPUS_UNIT_NUMBER 2
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Tally tally{ 9, 3 };
        Cell        cell{};

        cell.tag = CORPUS_UNIT_NUMBER;
        pass_on(std::int64_t{3});

        return tally.mean() + cell.tag + static_cast<std::int32_t>(Mode::idle);
    }
} // namespace corpus
