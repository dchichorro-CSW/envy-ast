/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pointer_member_order.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 8.9.1 and 8.7.2 (R374, R373).
********************************************************************************
*/

// R374 and R373 (C++ 8.9.1, 8.7.2) non-compliant: ordering the addresses of two
// different members of one object, and pointers whose origin is still written down.
// C++ is stricter than C here: the relational operators need two elements of one array,
// and two members of an object are not that, however they are laid out -- the members of
// one object reached through 'this' no less than through its name. Two members of two
// objects are two objects. Incrementing a pointer, or adding to it, keeps it in the
// array it addressed.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    struct Pair
    {
        std::int32_t first;
        std::int32_t second;
        std::int32_t low[4];
        std::int32_t high[4];

        bool ordered() const
        {
            return &first < &second; //@ R374
        }
    };

    bool members_of_one_object()
    {
        Pair                x{};
        const std::int32_t* second = &x.second;
        const std::int32_t* high   = x.high;
        bool                result = false;

        if (&x.first <= second) //@ R374
        {
            result = true;
        }

        if (x.low < high) //@ R374
        {
            result = !result;
        }

        return result;
    }

    bool members_of_two_objects()
    {
        Pair x{};
        Pair y{};

        return &x.first < &y.second; //@ R374
    }

    std::ptrdiff_t advanced()
    {
        std::int32_t        first[4]  = {}; //@ R399
        std::int32_t        second[4] = {}; //@ R399
        const std::int32_t* p         = first;

        ++p;
        first[0] = second[0];

        return p - second; //@ R373
    }

    bool added_to()
    {
        std::int32_t        first[8]  = {}; //@ R399
        std::int32_t        second[8] = {}; //@ R399
        const std::int32_t* p         = first;

        p += 3;
        first[0] = second[0];

        return p > second; //@ R374
    }
} // namespace corpus
