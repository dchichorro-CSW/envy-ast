/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_origin_lvalue_write.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.7.2 and 8.9.1 (R373, R374).
********************************************************************************
*/

// R373 and R374 (C++ 8.7.2, 8.9.1) compliant: a pointer written through the lvalue an
// increment or a compound assignment produces. In C++ '++p' and 'p += 1' are lvalues
// that name p itself, so assigning to one, or binding a reference to one and assigning
// through it, gives p a new value -- here the address of another array -- and its
// initializer no longer says where it points. Nothing is claimed about any of these.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    std::ptrdiff_t assigned_increment()
    {
        std::int32_t  first[4]  = {}; //@ R399
        std::int32_t  second[4] = {}; //@ R399
        std::int32_t* p         = first;

        (++p)    = second;
        first[0] = p[0];

        return p - second;
    }

    bool assigned_compound()
    {
        std::int32_t  first[4]  = {}; //@ R399
        std::int32_t  second[4] = {}; //@ R399
        std::int32_t* p         = first;

        (p += 1) = second; //@ R377
        first[0] = p[0];

        return p < (second + 4);
    }

    std::ptrdiff_t bound_to_increment()
    {
        std::int32_t   first[4]  = {}; //@ R399
        std::int32_t   second[4] = {}; //@ R399
        std::int32_t*  p         = first;
        std::int32_t*& alias     = ++p;

        alias    = second;
        first[0] = p[0];

        return p - second;
    }
} // namespace corpus
