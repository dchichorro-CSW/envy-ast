/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_param_member_calls.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1. A non-const member function called on the
 * object is a modification of it, whatever overloads sit beside it: the rule counts the
 * implicit this of a non-const member, and its own example calls a container's begin()
 * compliant although a const begin() exists. A range-based for calls begin() on its range,
 * through a pointer and through a reference alike. Until 2026-10-16 a const twin made the
 * call "followed through what it returns", which reported the pointer forms here and left
 * the reference forms silent.
 */
#include <cstddef>
#include <cstdint>
#include <vector>

namespace corpus
{
struct Table
{
    std::int32_t cells[4];

    std::int32_t& cell(std::int32_t index) &
    {
        return cells[index];
    }

    const std::int32_t& cell(std::int32_t index) const&
    {
        return cells[index];
    }

    void cell(std::int32_t index) && = delete;
};

struct Item
{
    std::int32_t size;
};

struct Bag
{
    Item items[2];

    Item* begin() &
    {
        return &items[0];
    }

    Item* end() &
    {
        return &items[2];
    }

    const Item* begin() const&
    {
        return &items[0];
    }

    const Item* end() const&
    {
        return &items[2];
    }

    void begin() && = delete;
    void end() && = delete;
};

struct Shelf
{
    Bag bag;
};

// The non-const cell() is called, though the const one would compile.
std::int32_t first_cell(Table* table)
{
    return table->cell(0);
}

// The range calls the non-const begin() of a non-const Bag.
std::int32_t total_size(Shelf* shelf)
{
    std::int32_t total = 0;

    for (const Item& item : shelf->bag)
    {
        total = total + item.size;
    }

    return total;
}

// The pointer forms of the standard's own compliant example.
std::vector<std::int32_t>::iterator start_of(std::vector<std::int32_t>* values)
{
    return values->begin();
}

std::int32_t first_of(std::vector<std::int32_t>* values)
{
    return (*values)[std::size_t{0U}];
}

std::int32_t sum_through_pointer(std::vector<std::int32_t>* values)
{
    std::int32_t total = 0;

    for (const std::int32_t each : *values)
    {
        total = total + each;
    }

    return total;
}

// The reference form of the same loop: the traversal never visits the loop's own call of
// begin(), so it was reported until the loop itself was asked.
std::int32_t sum_through_reference(std::vector<std::int32_t>& values)
{
    std::int32_t total = 0;

    for (const std::int32_t each : values)
    {
        total = total + each;
    }

    return total;
}
} // namespace corpus
