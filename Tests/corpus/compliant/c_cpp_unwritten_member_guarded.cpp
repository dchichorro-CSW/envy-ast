/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unwritten_member_guarded.cpp
* Description: Compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 compliant — MISRA C++:2023 Rule 11.6.2, the member-level clause, where a
 * member of the same aggregate decides whether the unwritten member is read. A tag or
 * a flag beside the value, tested before the value is used, is the ordinary way to
 * write that, and here it is set so that the read never runs:
 *
 *   - an if on the flag around the read;
 *   - a macro accessor whose '?:' tests the flag;
 *   - a return on the flag before the read.
 *
 * Whether such a read runs is a question about values, and nothing is said where any
 * condition in the function reads the aggregate (since 2026-10-17; each of these was
 * a Mandatory finding before). A union member written makes the union written, the
 * members of a union being one object.
 */
#include <cstdint>

namespace corpus
{
std::int32_t use(std::int32_t value);

struct Tagged
{
    bool         present;
    std::int32_t value;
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

#define TAGGED_VALUE(item) (((item).present) ? (item).value : 0) //@ R436

std::int32_t guarded_by_if()
{
    Tagged item;                                //@ R420

    item.present = false;
    if (item.present)
    {
        return use(item.value);
    }

    return 0;
}

std::int32_t guarded_by_accessor()
{
    Tagged item;                                //@ R420

    item.present = false;

    return TAGGED_VALUE(item);
}

std::int32_t guarded_by_return()
{
    Tagged item;                                //@ R420

    item.present = false;
    if (!item.present)
    {
        return 0;
    }

    return use(item.value);
}

std::int32_t union_written()
{
    Holder holder;                              //@ R420

    holder.count     = 1;
    holder.word.real = 1.0F;

    return holder.word.whole;
}
} // namespace corpus
