/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_origin_redeclared.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.9.1 and 8.7.2 (R374, R373).
********************************************************************************
*/

// R374 and R373 (C++ 8.9.1, 8.7.2) compliant: pointers into one array that is declared
// more than once. A static data member is declared in its class and defined outside
// it, and an array at namespace scope may be declared before it is defined; a constant
// pointer written between the two names the first declaration, and a cursor written
// after names the second, but both declare one array. Until 2026-10-16 the two
// declarations were compared as two objects, and every one of these was reported.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    struct Pool
    {
        static std::int32_t data[8]; //@ R340 R399
    };

    std::int32_t* const pool_end = &Pool::data[8];
    std::int32_t        Pool::data[8];             //@ R340 R399

    extern std::int32_t g_ring[8];                 //@ R399
    std::int32_t* const ring_start = &g_ring[0];
    std::int32_t        g_ring[8];                 //@ R340 R399

    bool pool_full()
    {
        std::int32_t* const top = &Pool::data[7];

        return top < pool_end;
    }

    std::ptrdiff_t pool_span()
    {
        return pool_end - &Pool::data[0];
    }

    bool ring_order()
    {
        const std::int32_t* later = &g_ring[5];

        return ring_start <= later;
    }
} // namespace corpus
