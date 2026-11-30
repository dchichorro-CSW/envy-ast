/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_pure.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, predicates that only compute their answer.
 * Lambdas that read what they capture, by reference, by copy and through this; one that
 * calls begin() and end() on a vector it captures by reference, which are not const and
 * changes nothing (a call the library does not specify as modifying is passed over);
 * writes to the predicate's own locals, to a parameter taken by value and to a member of
 * one; a local pointer to a local, and a pointer parameter moved to a local
 * before it is written through; an increment nothing evaluates; a nested lambda that
 * writes a capture and is never called; a branch an if constexpr discards; a class with
 * a const call operator used by an algorithm and by a set that is filled; a class whose non-const call
 * operator takes the wrong number of arguments for the use; the library's own function
 * objects and wrappers; std::cref of a const object; and a generic comparison that only
 * reads.
 */
#include <algorithm>
#include <cstdint>
#include <functional>
#include <set>
#include <type_traits>
#include <vector>

namespace corpus
{
struct Point
{
    std::int32_t x;
    std::int32_t y;
};

struct Less
{
    bool operator()(std::int32_t left, std::int32_t right) const
    {
        return left < right;
    }
};

struct WrongArity
{
    bool operator()(std::int32_t left, std::int32_t right, std::int32_t extra)
    {
        return (left + extra) < right;
    }
    bool operator()(std::int32_t value) const
    {
        return value > 0;
    }
};

bool is_small(std::int32_t value)
{
    return value < 10;
}

class Limits
{
public:
    bool any_above(const std::vector<std::int32_t>& values) const
    {
        return std::any_of(values.cbegin(), values.cend(), [this](std::int32_t value) { return value > limit; });
    }

private:
    std::int32_t limit = 10;
};

bool readers(const std::vector<std::int32_t>& values, const std::vector<std::int32_t>& bounds,
             const std::int32_t& threshold)
{
    const std::int32_t        lowest = 0;
    std::vector<std::int32_t> copy   = values;

    const bool by_reference =
        std::any_of(values.cbegin(), values.cend(), [&threshold](std::int32_t value) { return value > threshold; });
    const bool by_copy = std::any_of(values.cbegin(), values.cend(), [lowest](std::int32_t value) { return value < lowest; });
    const bool walks   = std::any_of(bounds.cbegin(), bounds.cend(), [&copy](std::int32_t bound) {
        return std::find(copy.begin(), copy.end(), bound) != copy.end();
    });
    return by_reference && by_copy && walks;
}

bool own_writes(const std::vector<Point>& points)
{
    return std::any_of(points.cbegin(), points.cend(), [](Point point) {
        std::int32_t sum = 0;
        point.x += 1;
        sum = point.x + point.y; //@ R302
        std::int32_t  local = 0;
        std::int32_t* first = &local;
        *first              = sum;
        return local > 0;
    });
}

bool moves_then_writes(std::int32_t* target)
{
    std::int32_t scratch = 0;
    target               = &scratch; //@ R302
    *target              = 1;
    return scratch > 0;
}

bool quiet_operands(const std::vector<std::int32_t>& values, std::int32_t& counter)
{
    return std::any_of(values.cbegin(), values.cend(), [&counter](std::int32_t value) {
        const auto later = [&counter]() { ++counter; };
        static_cast<void>(later);
        if constexpr (std::is_same_v<decltype(value), double>)
        {
            ++counter;
        }
        return value > static_cast<std::int32_t>(sizeof(++counter));
    });
}

bool library_objects(std::vector<std::int32_t>& values, const std::vector<std::int32_t*>& pointers)
{
    std::set<std::int32_t, Less> ordered(values.cbegin(), values.cend());
    std::sort(values.begin(), values.end(), Less());
    std::sort(values.begin(), values.end(), std::greater<>());
    std::sort(values.begin(), values.end(), [](const auto& left, const auto& right) { return left < right; });
    const Less                              compare;
    const std::function<bool(std::int32_t)> wrapped = is_small;
    const bool by_arity   = std::any_of(values.cbegin(), values.cend(), WrongArity());
    const bool by_not_fn  = std::any_of(values.cbegin(), values.cend(), std::not_fn(is_small));
    const bool by_wrapper = std::any_of(values.cbegin(), values.cend(), wrapped);
    const bool by_cref    = std::is_sorted(values.cbegin(), values.cend(), std::cref(compare));
    const bool by_moved   = std::all_of(pointers.cbegin(), pointers.cend(), moves_then_writes);
    return by_arity && by_not_fn && by_wrapper && by_cref && by_moved && !ordered.empty();
}
} // namespace corpus
