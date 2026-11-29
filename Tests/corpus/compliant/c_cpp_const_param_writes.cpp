/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_param_writes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1. Parameters whose target IS changed,
 * through C++'s own ways of writing an object: assigning to a member of class type calls
 * a member operator=; a non-const operator[] hands back a reference that is written; a
 * non-const member function may write; and a reference to non-const lets the callee
 * write. Each is a call the walk once read as a copy, which reported every one of these
 * parameters -- thirty-three such findings in the ImGui reference build.
 */
#include <cstdint>

namespace corpus
{
struct Vector2
{
    float x;
    float y;
};

struct Array4
{
    std::int32_t items[4];

    std::int32_t& at(std::int32_t index) &
    {
        return items[index];
    }
};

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
    Bag   bag;
    Item* pointers[2];
};

struct Window
{
    Vector2      size;
    Array4       slots;
    std::int32_t count;

    void touch()
    {
        count = count + 1;
    }
};

void set_size(Window* window, const Vector2& size)
{
    window->size = size;
}

void set_slot(Window* window, std::int32_t index)
{
    window->slots.at(index) = 3;
}

void touch_through(Window* window)
{
    window->touch();
}

void reset(std::int32_t& target)
{
    target = 0;
}

void reset_count(Window* window)
{
    reset(window->count);
}

// A member with a const twin is still a non-const member called on the object, which the
// rule counts as a modification -- and here the reference it returns is written as well.
void fill(Table* table)
{
    table->cell(0) = 1;
}

// A range-based for that writes the elements: its variable is a reference to non-const,
// spelled out or deduced.
void clear_sizes(Shelf* shelf)
{
    for (Item& item : shelf->bag)
    {
        item.size = 0;
    }
}

void set_sizes(Shelf* shelf)
{
    for (auto& item : shelf->bag)
    {
        item.size = 1;
    }
}
} // namespace corpus
