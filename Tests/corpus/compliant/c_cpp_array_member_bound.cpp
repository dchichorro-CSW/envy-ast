/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_array_member_bound.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

// R372 (C++ 8.7.1) compliant: arithmetic that stays inside an array member or a single
// object, or reaches one past its end. In C++ that includes a subscript one past the end:
// forming the pointer is this rule's question, and reading through it is another's. A
// trailing one-element array reached through a pointer is the placeholder of a structure
// allocated larger than its declaration, and an index past it says nothing certain.
#include <cstdint>

namespace corpus
{
    struct Samples
    {
        std::int32_t values[10];
        std::int32_t count;
    };

    struct Text
    {
        std::int32_t length;
        char         chars[1];
    };

    std::int32_t declared_object()
    {
        Samples             s{};
        const std::int32_t* end    = s.values + 10;
        std::int32_t        result = s.values[9];

        result += s.values[0];

        return result + static_cast<std::int32_t>(end - &s.values[0]);
    }

    std::int32_t through_pointers(const Samples* sp, const Text* tp)
    {
        return sp->values[9] + ((tp->chars[5] == 'a') ? 1 : 0);
    }

    std::int32_t single_object()
    {
        std::int32_t        level  = 4;
        const std::int32_t* end    = &level + 1;
        std::int32_t        result = *(&level + 0);

        return result + static_cast<std::int32_t>(end - &level);
    }
} // namespace corpus
