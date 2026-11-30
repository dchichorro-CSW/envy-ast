/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_results.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and the object an assignment yields. An
 * assignment, a compound assignment, a prefix increment and a class's trivial
 * assignment yield the object they wrote, and where that object is bound to a
 * reference, has its address taken or is handed to a reference parameter, something
 * this function cannot see may read it later: the object is let go. A base's assignment
 * reached on a derived object writes the base alone, and is not a write of the whole.
 * And a mention discarded on the left of a comma is a read, as a mention on its own is.
 */
#include <algorithm>
#include <cstdint>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void keep(std::int32_t& kept);
void report_all();

struct Pair
{
    std::int32_t first;
    std::int32_t second;
};

struct Base
{
    std::int32_t value;
};

struct Derived : Base
{
    using Base::operator=;
    std::int32_t extra;
};

std::int32_t bound_to_increment()
{
    std::int32_t  count = produce(0);
    std::int32_t& kept  = ++count;
    count               = 5;
    return kept;
}

std::int32_t bound_to_assignment()
{
    std::int32_t  count = produce(0);
    std::int32_t& kept  = (count = 1); //@ R377
    count               = 7;
    return kept;
}

std::int32_t handed_to_reference_parameter()
{
    std::int32_t count = produce(0);
    keep(count = 1); //@ R377
    count = 2;
    report_all();
    count = 3;
    return count;
}

std::int32_t address_of_compound_assignment()
{
    std::int32_t  count = produce(0);
    std::int32_t* at    = &(count += 1); //@ R377
    count               = 9;
    return *at;
}

std::int32_t bound_to_class_assignment(const Pair& other)
{
    Pair  pair{ 0, 0 };
    Pair& kept  = (pair = other);
    pair.first  = 4;
    return kept.first;
}

std::int32_t kept_by_a_library_call(const std::int32_t& limit)
{
    std::int32_t        count  = produce(0);
    const std::int32_t& larger = std::max(++count, limit);
    count                      = 0;
    return larger;
}

std::int32_t member_handed_on()
{
    Pair pair{ 0, 0 };
    keep(pair.first = 1); //@ R377
    pair.first = 2;
    report_all();
    pair.first = 3;
    return pair.first;
}

std::int32_t base_part_assigned(const Base& from)
{
    Derived derived{};
    derived.extra = 5;
    derived       = from;
    return derived.extra;
}

std::int32_t base_part_assigned_over_list(const Base& from)
{
    Derived derived{ { 1 }, 2 };
    derived = from;
    return derived.extra;
}

std::int32_t discarded_left_of_comma()
{
    std::int32_t count = produce(0);
    static_cast<void>((count, 0)); //@ R378
    count = 2;
    return count;
}
} // namespace corpus
