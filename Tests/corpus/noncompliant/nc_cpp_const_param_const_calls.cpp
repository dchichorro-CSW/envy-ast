/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_param_const_calls.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1. Only const members are called on the
 * object, or it is reached through a reference to const, so its target could be
 * const-qualified: the standard's own non-compliant example calls cbegin(). The pointer
 * forms of it, and the forms a cast, a return and a range-based for give it.
 */
#include <cstddef>
#include <cstdint>
#include <vector>

namespace corpus
{
struct Item
{
    std::int32_t size;
};

struct Shelf
{
    Item items[2];
};

struct Fixed
{
    std::int32_t values[2];

    const std::int32_t* begin() const&
    {
        return &values[0];
    }

    const std::int32_t* end() const&
    {
        return &values[2];
    }

    void begin() && = delete;
    void end() && = delete;
};

std::vector<std::int32_t>::const_iterator cstart_of(std::vector<std::int32_t>* values) //@ R392
{
    return values->cbegin();
}

std::size_t count_of(std::vector<std::int32_t>* values)  //@ R392
{
    return values->size();
}

const std::int32_t& peek(std::int32_t* value)           //@ R392
{
    return *value;
}

std::int32_t size_via_cast(Item* item)                  //@ R392
{
    return static_cast<const Item&>(*item).size;
}

// An array is walked with no call, and a reference to const reads it.
std::int32_t total_items(Shelf* shelf)                  //@ R392
{
    std::int32_t total = 0;

    for (const Item& each : shelf->items)
    {
        total = total + each.size;
    }

    return total;
}

// A range with only a const begin(): the loop calls nothing that could modify it.
std::int32_t total_fixed(Fixed& fixed)                  //@ R392
{
    std::int32_t total = 0;

    for (const std::int32_t each : fixed)
    {
        total = total + each;
    }

    return total;
}
} // namespace corpus
