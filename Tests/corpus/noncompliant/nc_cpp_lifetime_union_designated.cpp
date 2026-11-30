/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_union_designated.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

//@std c++20
// R341 (C++ 6.8.1) non-compliant: a C++20 designated initializer begins the lifetime of
// the member it names, so a read of another member whose bytes hold no object of the type
// read reaches an object that has not begun its lifetime -- whichever member comes first
// in the declaration.
#include <cstdint>

namespace corpus
{
    union Word //@ R407
    {
        std::int32_t  whole;
        std::uint16_t halves[2];
    };

    std::int32_t designated_halves_read_whole()
    {
        Word word = { .halves = { 1U, 2U } };

        return word.whole; //@ R341
    }

    std::uint16_t designated_whole_read_half()
    {
        Word word = { .whole = 4 };

        return word.halves[0]; //@ R341
    }

    std::int32_t designated_then_written_then_read()
    {
        Word word = { .whole = 4 };

        word.halves[1] = 8U;

        return word.whole; //@ R341
    }
} // namespace corpus
