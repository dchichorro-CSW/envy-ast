/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_odr_units_differ.
********************************************************************************
*/

#include "narrow.hpp"
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Tally tally{ 1, 2 };
        const Grade grade{};
        const Gauge gauge{ 3 };

        pass_on(4); //@ R352

        return static_cast<std::int32_t>(tally.total) + tally.steps + gauge.scaled() +
               busy_code() + scaled_by(2) + made_local(3) + local_size() +
               static_cast<std::int32_t>(grade.level) + ((label()[0] == 'm') ? 1 : 0) +
               static_cast<std::int32_t>(Mode::busy);
    }
} // namespace corpus
