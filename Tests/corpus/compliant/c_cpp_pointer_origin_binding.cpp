/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_origin_binding.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.9.1 and 8.7.2 (R374, R373).
********************************************************************************
*/

// R374 and R373 (C++ 8.9.1, 8.7.2) compliant: structured bindings that name elements of
// one array. A binding is not an object of its own but a name for part of the object
// its declaration decomposed -- here an element of an array, whether the declaration
// binds the array by reference or copies it -- so the addresses of two bindings, or of
// a binding and an element of the array itself, are addresses in one array. Until
// 2026-10-16 each binding was read as an object of its own, and every one of these was
// reported.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    bool ordered_by_reference()
    {
        std::int32_t values[2] = { 1, 2 }; //@ R399
        auto& [low, high]      = values;

        return &low < &high;
    }

    std::ptrdiff_t distance_by_reference()
    {
        std::int32_t values[2] = { 1, 2 }; //@ R399
        auto& [low, high]      = values;

        return &high - &low;
    }

    bool ordered_copy()
    {
        std::int32_t values[2] = { 1, 2 }; //@ R399
        auto [low, high]       = values;   //@ R399

        high = low;

        return &low <= &high;
    }

    bool binding_and_element()
    {
        std::int32_t values[3] = { 1, 2, 3 }; //@ R399
        auto& [first, second, third] = values;

        third = second;

        return &first < &values[2];
    }
} // namespace corpus
