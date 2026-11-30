/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_origin_retargeted.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.7.2 and 8.9.1 (R373, R374).
********************************************************************************
*/

// R373 and R374 (C++ 8.7.2, 8.9.1) compliant: a pointer whose initializer no longer
// says where it points, and an address in the same array by another name. Each pointer
// below was given one array and then something else -- assigned, reset through a
// reference parameter, written through a reference bound to it, changed inside a lambda
// that captured it by reference, or swapped -- so where it points when it is subtracted
// or ordered cannot be told from its declaration, and nothing is claimed. Until
// 2026-10-16 the initializer was taken as the answer whatever followed it, and every
// one of these was reported. A reference to an element designates that element, so an
// address taken through it is still in the array.
#include <cstddef>
#include <cstdint>
#include <utility>

namespace corpus
{
    std::int32_t  g_first[4]  = {};      //@ R340 R399
    std::int32_t  g_second[4] = {};      //@ R340 R399
    std::int32_t* g_cursor    = g_first; //@ R340

    void reset(std::int32_t*& slot)
    {
        slot = g_second;
    }

    void move_cursor()
    {
        g_cursor = g_second;
    }

    std::ptrdiff_t reassigned()
    {
        std::int32_t  first[4]  = {}; //@ R399
        std::int32_t  second[4] = {}; //@ R399
        std::int32_t* p         = first;

        p    = second + 1; //@ R302
        p[0] = first[0];

        return p - second;
    }

    bool reset_through_reference()
    {
        std::int32_t  local[4] = {}; //@ R399
        std::int32_t* p        = &local[0];

        reset(p);
        p[0] = local[0];

        return p < g_second;
    }

    bool written_through_reference()
    {
        std::int32_t   first[4]  = {}; //@ R399
        std::int32_t   second[4] = {}; //@ R399
        std::int32_t*  p         = first;
        std::int32_t*& alias     = p;

        alias = second;
        p[0]  = first[0];

        return p < (second + 4);
    }

    bool changed_in_lambda()
    {
        std::int32_t  first[4]  = {}; //@ R399
        std::int32_t  second[4] = {}; //@ R399
        std::int32_t* p         = first;
        auto          move      = [&p, &second]() { p = second; };

        move();
        p[0] = first[0];

        return p < second;
    }

    bool swapped()
    {
        std::int32_t  first[4]  = {}; //@ R399
        std::int32_t  second[4] = {}; //@ R399
        std::int32_t* p         = first;
        std::int32_t* q         = second;

        std::swap(p, q);
        p[0] = q[0];

        return q < first;
    }

    std::ptrdiff_t global_pointer()
    {
        return g_cursor - g_second;
    }

    bool element_reference()
    {
        std::int32_t        values[8] = {}; //@ R399
        const std::int32_t& element   = values[1];

        return &element < &values[4];
    }

    bool row_reference()
    {
        std::int32_t grid[3][4] = {}; //@ R399
        std::int32_t (&row)[4]  = grid[1];

        row[0] = 1;

        return &row[0] < &grid[1][3];
    }

    bool last_reference()
    {
        std::int32_t  values[8] = {}; //@ R399
        std::int32_t& last      = values[7];

        last = 1;

        return &values[0] <= &last;
    }
} // namespace corpus
