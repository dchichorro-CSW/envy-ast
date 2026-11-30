/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_union_member_copy.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.18.1 (R376).
********************************************************************************
*/

// R376 (C++ 8.18.1) compliant: copies that move no bytes of a union or an array over
// themselves. An element of a POINTER member of a union is not in the union -- the
// store goes through the pointers, and copies nothing between the union's members.
// The same member on both sides is outside the rule; memmove is defined on overlapping
// ranges, the complete overlap included; a length of zero copies nothing; and two calls
// to one function may return two different buffers.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace corpus
{
    union Handles //@ R407
    {
        std::int32_t* first;
        std::int32_t* second;
    };

    std::uint8_t* next_buffer();

    struct Record
    {
        std::uint8_t bytes[8];
    };

    Record* record_at(std::uint32_t index);

    void through_pointer_members(Handles& h)
    {
        h.first[1] = h.second[0];
        h.first    = h.first;
        *h.first   = *h.second;
        h.second[2] = h.first[3];
    }

    void separate_ranges(std::array<std::int16_t, 20>& values)
    {
        // Indexed and sized in std::size_t, the type of the library's parameters, so
        // that Rule 7.0.6 (R352) has no conversion of an argument to report.
        constexpr std::size_t start  = 0U;
        constexpr std::size_t middle = 10U;

        std::memmove(&values[start], &values[start], 4U * sizeof(values[start])); //@ R303 R467
        std::memcpy(&values[start], &values[start], std::size_t{0U}); //@ R303 R467
        std::memcpy(&values[middle], &values[start], 4U * sizeof(values[start])); //@ R303 R467
        std::memcpy(next_buffer(), next_buffer(), std::size_t{8U}); //@ R303 R467
        std::memcpy(next_buffer() + 1, next_buffer(), std::size_t{4U}); //@ R303 R467
        std::memcpy(&record_at(1U)->bytes[0], &record_at(1U)->bytes[0], std::size_t{4U}); //@ R303 R467
    }
} // namespace corpus
