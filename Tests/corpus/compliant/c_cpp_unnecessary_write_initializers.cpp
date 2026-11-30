/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_initializers.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and what an initialization writes. One that
 * gives every member a value -- braces, default member initializers, a constructor
 * whose member initializers set each member -- is one write of the whole object, as
 * the guideline's own example with braces is, so a member written afterwards
 * overwrites nothing and the object observed through one member observes the rest.
 * One that leaves members without a value writes nothing this rule counts, however it
 * is spelled: a constructor whose body is empty and whose initializers set nothing,
 * called through a functional cast, a static_cast, either arm of a conditional or a
 * default member initializer in braces -- so assigning the whole object afterwards
 * overwrites no value.
 */
#include <cstdint>

namespace corpus
{
struct PointDefaults
{
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
};

struct PointZeroed
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;

    PointZeroed() : x(0), y(0), z(0)
    {
    }

    PointZeroed(std::int32_t across, std::int32_t down) : x(across), y(down), z(0)
    {
    }
};

struct Lazy
{
    std::int32_t value; //@ R420

    explicit Lazy(std::int32_t)
    {
    }
};

struct NoValue
{
};

struct Cells
{
    std::int32_t cells[4]; //@ R420

    explicit Cells(NoValue)
    {
    }
};

struct Holder
{
    Lazy inner = Lazy(5);
};

Lazy  pick_lazy();
Cells pick_cells();

std::int32_t parts_after_defaults(std::int32_t value)
{
    PointDefaults point;
    point.x = value;
    point.z = value;
    return point.y;
}

std::int32_t parts_after_zeroing(std::int32_t value)
{
    PointZeroed point;
    point.x = value;
    point.y = value;
    return point.x;
}

std::int32_t parts_after_value_constructor(std::int32_t value)
{
    PointZeroed point{ 1, 2 };
    point.x = value;
    point.y = value;
    return point.z;
}

std::int32_t nothing_by_functional_cast()
{
    Lazy lazy = Lazy(5);
    lazy      = pick_lazy();
    return lazy.value;
}

std::int32_t nothing_by_static_cast()
{
    Lazy lazy = static_cast<Lazy>(7);
    lazy      = pick_lazy();
    return lazy.value;
}

std::int32_t nothing_either_way(bool late)
{
    Lazy lazy = late ? Lazy(1) : Lazy(2);
    lazy      = pick_lazy();
    return lazy.value;
}

std::int32_t nothing_by_tag()
{
    auto cells = Cells(NoValue{});
    cells      = pick_cells();
    return cells.cells[0];
}

std::int32_t nothing_by_member_default(const Holder& from)
{
    Holder holder{};
    holder = from;
    return holder.inner.value;
}
} // namespace corpus
