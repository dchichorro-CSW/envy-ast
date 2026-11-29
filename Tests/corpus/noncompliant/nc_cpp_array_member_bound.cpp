/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_array_member_bound.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

// R372 (C++ 8.7.1) non-compliant: pointer arithmetic, written as a subscript or as an
// addition, that forms a pointer outside an array member or outside a single object.
// Each member is an object of its own, and an object that is not an array counts as an
// array of one element. C++ hands the dereference of the one-past-the-end pointer to
// another rule, so only beyond that is reported -- two past a single object, and more
// than one past a member's last element.
#include <cstdint>

namespace corpus
{
    struct Samples
    {
        std::int32_t values[10];
        std::int32_t count;
    };

    struct Framed
    {
        std::int32_t  length;
        std::uint8_t  body[4];
    };

    std::int32_t declared_object()
    {
        Samples              s{};
        const std::int32_t*  beyond = s.values + 11; //@ R372
        std::int32_t         result = s.values[11];  //@ R372

        result += s.values[-1]; //@ R372

        return result + *beyond;
    }

    std::int32_t through_pointers(const Samples* sp, const Framed* fp)
    {
        return sp->values[11] + static_cast<std::int32_t>(fp->body[7]); //@ R372 R372
    }

    std::int32_t single_object()
    {
        std::int32_t        level  = 0;
        const std::int32_t* p      = &level + 2; //@ R372
        const std::int32_t* before = &level - 1; //@ R372
        std::int32_t        result = (&level)[2]; //@ R372

        return result + *p + *before;
    }
} // namespace corpus
