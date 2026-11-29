/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_member_static_ref.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.9.1 (R374).
********************************************************************************
*/

// R374 (C++ 8.9.1) compliant: members that are not part of the object they are named
// through. A static data member is one object however many instances name it, so
// '&a.count' and '&b.count' are the same address, and elements of a static array
// member are elements of one array; a reference member designates whatever it was
// bound to, here elements of one array. Only a non-static, non-reference member is a
// sub-object of the object before the dot, and only such a member is reduced to it.
#include <cstdint>

namespace corpus
{
    std::int32_t g_shared[4] = {}; //@ R340 R399

    struct Gauge
    {
        static std::int32_t count;    //@ R340
        static std::int32_t table[4]; //@ R340 R399
        std::int32_t&       ref;
    };

    std::int32_t Gauge::count = 0;    //@ R340
    std::int32_t Gauge::table[4] = {}; //@ R340 R399

    bool same_static(const Gauge& a, const Gauge& b)
    {
        return &a.count <= &b.count;
    }

    bool static_array(const Gauge& a, const Gauge& b)
    {
        return &a.table[1] < &b.table[3];
    }

    bool bound_references()
    {
        const Gauge a{ g_shared[0] };
        const Gauge b{ g_shared[2] };

        return &a.ref < &b.ref;
    }
} // namespace corpus
