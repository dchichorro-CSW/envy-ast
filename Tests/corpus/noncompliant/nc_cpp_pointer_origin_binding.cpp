/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pointer_origin_binding.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 8.9.1 and 8.7.2 (R374, R373).
********************************************************************************
*/

// R374 and R373 (C++ 8.9.1, 8.7.2) non-compliant: structured bindings that name parts of
// two different objects, or two members of one. A binding is followed to what it names,
// so bindings into two arrays are still two arrays -- ordered or subtracted -- and two
// bindings of one structure are two of its members, which are not elements of one
// array.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    struct Span
    {
        std::int32_t low;
        std::int32_t high;
    };

    bool two_arrays()
    {
        std::int32_t first[2]  = { 1, 2 }; //@ R399
        std::int32_t second[2] = { 3, 4 }; //@ R399
        auto& [a0, a1]         = first;
        auto& [b0, b1]         = second;

        a1 = b0;

        return &a0 < &b1; //@ R374
    }

    std::ptrdiff_t two_arrays_apart()
    {
        std::int32_t first[2]  = { 1, 2 }; //@ R399
        std::int32_t second[2] = { 3, 4 }; //@ R399
        auto& [a0, a1]         = first;
        auto& [b0, b1]         = second;

        a1 = b0;

        return &b1 - &a0; //@ R373
    }

    bool two_members()
    {
        Span s{ 1, 2 };
        auto& [low, high] = s;

        return &low < &high; //@ R374
    }
} // namespace corpus
