/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_overwritten.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1, values overwritten before anything
 * reads them. One overwrite is reported where it overwrites, as the guideline's example
 * marks it; a value overwritten in several places, or overwritten on some paths and
 * abandoned on the others, is reported where it was written. Members and elements count
 * as objects of their own, so writing one twice is reported while another is read; a
 * whole-object assignment overwrites every member; an element is overwritten only at an
 * index both writes name.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
struct Pair
{
    std::uint32_t a;
    std::uint32_t b;
};

struct Outer
{
    Pair         inner;
    std::int32_t count;
};

std::int32_t produce(std::int32_t seed);
bool decide();
void consume(std::int32_t value);
Pair make_pair_value();

std::int32_t placeholder_then_value()
{
    std::int32_t level = 0;
    level = produce(1); //@ R302
    return level;
}

std::int32_t placeholder_both_branches()
{
    std::int32_t chosen = -1; //@ R302

    if (decide())
    {
        chosen = produce(2);
    }
    else
    {
        chosen = produce(3);
    }

    return chosen;
}

std::uint32_t member_twice()
{
    Pair pair{};
    pair.a = 1U;
    pair.a = 2U; //@ R302
    return pair.b;
}

std::int32_t element_twice()
{
    std::int32_t values[4] = {}; //@ R399
    values[1] = 5;
    values[1] = 6; //@ R302
    return values[2];
}

std::uint32_t whole_overwrites_parts(const Pair& other)
{
    Pair copy{};
    copy = other; //@ R302
    return copy.a;
}

std::uint32_t enclosing_member(std::int32_t count)
{
    Outer outer{};
    outer.inner.a = 1U;
    outer.inner   = make_pair_value(); //@ R302
    outer.count   = count;
    return outer.inner.b + static_cast<std::uint32_t>(outer.count);
}

std::size_t hoisted_counter(std::size_t limit)
{
    std::size_t index = 0U;
    std::size_t sum   = 0U;

    for (index = 0U; index < limit; ++index) //@ R302 R384
    {
        sum += index;
    }

    return sum;
}

std::int32_t grid_cell()
{
    std::int32_t grid[3][2] = {}; //@ R399
    grid[2][1] = 4;
    grid[2][1] = 5; //@ R302
    return grid[0][0];
}

std::int32_t falls_through(std::int32_t key)
{
    std::int32_t result = 0;

    switch (key)
    {
        case 1:
            result = 10;
            [[fallthrough]];
        case 2:
            result = 20; //@ R302
            break;
        default:
            break;
    }

    return result;
}
} // namespace corpus
