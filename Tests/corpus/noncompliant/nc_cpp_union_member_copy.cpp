/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_union_member_copy.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.18.1 (R376).
********************************************************************************
*/

// R376 (C++ 8.18.1) non-compliant: a copy from one member of a union to a different
// member, and memcpy over a range of an array onto that same range. C++ names any copy
// between two different members of one union, with no exception for members of one
// type or for elements that happen to occupy different bytes, so what MISRA C permits
// as an exact overlap is still a finding here. memcpy over a range and itself is a
// complete overlap, which only memmove is defined for. The second copy also reads
// other_halves while whole is the member whose lifetime began last -- an int16_t read
// where an int32_t lives, which Rule 6.8.1 reports (R341); the third reads an element
// of other_halves at the offset of an element of halves of its own type, which it
// does not.
#include <array>
#include <cstdint>
#include <cstring>

namespace corpus
{
    union Cell //@ R407
    {
        std::int32_t whole;
        std::int32_t alias;
        std::int16_t halves[4];
        std::int16_t other_halves[4];
    };

    std::int32_t members_of_one_union()
    {
        Cell c{};

        c.whole     = c.alias;           //@ R376
        c.halves[1] = c.other_halves[0]; //@ R376 R341
        c.halves[2] = c.other_halves[2]; //@ R376

        return c.halves[2]; //@ R352
    }

    void one_range(std::array<std::int16_t, 20>& values)
    {
        std::memcpy(&values[0], &values[0], 4U * sizeof(values[0])); //@ R303 R376 R467 R352 R352
        std::memcpy(&values[2], &values[2], 2U * sizeof(values[0])); //@ R303 R376 R467 R352 R352
        std::memcpy(&values[1], &values[0], 4U * sizeof(values[0])); //@ R303 R376 R467 R352 R352
    }
} // namespace corpus
