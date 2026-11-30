/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unwritten_member_unguarded.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 non-compliant — MISRA C++:2023 Rule 11.6.2, the member-level clause, kept
 * where the guard added on 2026-10-17 does not apply: a condition reads something
 * other than the aggregate, so it says nothing about which of its members are set.
 *
 *   - a parameter tested before the read;
 *   - a loop whose condition is a counter;
 *   - a union member never written beside a member that is: the union is one object,
 *     found at any depth of the chain of members.
 */
#include <cstdint>

namespace corpus
{
struct Pair
{
    std::int32_t first;
    std::int32_t second;
};

union Word                                      //@ R407
{
    std::int32_t whole;
    float        real;
};

struct Holder
{
    std::int32_t count;
    Word         word;
};

std::int32_t tested_parameter(bool wanted)
{
    Pair pair;                                  //@ R420

    pair.first = 1;
    if (wanted)
    {
        return pair.second;                     //@ R402
    }

    return 0;
}

std::int32_t read_in_loop(std::int32_t times)
{
    Pair         pair;                          //@ R420
    std::int32_t total = 0;

    pair.first = 2;
    for (std::int32_t pass = 0; pass < times; ++pass)
    {
        total += pair.second;                   //@ R402
    }

    return total;
}

std::int32_t union_never_written()
{
    Holder holder;                              //@ R420

    holder.count = 3;

    return holder.word.whole;                   //@ R402
}
} // namespace corpus
