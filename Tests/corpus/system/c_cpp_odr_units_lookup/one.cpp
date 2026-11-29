/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_lookup.
********************************************************************************
*/

#include <cstddef>
#include <cstdint>

namespace corpus
{
    using std::int64_t;
    using std::size_t; //@ R318
} // namespace corpus

#include "aligned.hpp" //@ R437
#include "shared.hpp"  //@ R437

namespace corpus
{
    std::int32_t use_one()
    {
        const Record record{ next_index(std::size_t{1U}), widen(2) };

        return static_cast<std::int32_t>(record.length + storage_alignment()) +
               static_cast<std::int32_t>(record.total);
    }
} // namespace corpus
