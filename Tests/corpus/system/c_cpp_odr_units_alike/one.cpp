/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_alike.
********************************************************************************
*/

#define CORPUS_UNIT_NUMBER 1
#include "extra.hpp"
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Tally tally{ 6, 2 };
        Cell        cell{};

        cell.tag = CORPUS_UNIT_NUMBER;
        pass_on(std::int64_t{1});
        record_extra(std::int64_t{2});

        return tally.mean() + cell.tag + static_cast<std::int32_t>(Mode::busy);
    }
} // namespace corpus
