/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_functions_templates.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, functions and templates handed to the
 * standard library as predicates. A function named directly and by address that writes
 * an object of namespace scope, one that writes through its reference parameter, one
 * that writes through a pointer parameter it never moves, and a function template's
 * specialization -- each reported at the function's definition. Then what is judged in
 * its instantiations: a generic lambda instantiated by the algorithm, a class template
 * comparison with a mutable counter whose call operator the algorithm instantiates, a
 * lambda written in a function template that is instantiated, and a predicate handed
 * over inside the body of a generic lambda that is called -- a body the traversal never
 * reaches, walked here for this rule alone.
 *
 * A function template nothing instantiates is not judged: unused() below holds the same
 * call unmarked.
 */
#include <algorithm>
#include <cstdint>
#include <vector>

namespace corpus
{
std::int32_t calls_made = 0;   //@ R340

bool counts_calls(std::int32_t value)   //@ R472
{
    ++calls_made;
    return value > 0;
}

bool clears_value(std::int32_t& value)   //@ R472
{
    value = 0;
    return true;
}

bool bumps_pointee(std::int32_t* value)   //@ R472
{
    *value += 1;
    return true;
}

template <typename Value>
bool counts_typed(Value value)   //@ R472
{
    ++calls_made;
    return value > 0;
}

template <typename Value>
struct Counting   //@ R472
{
    mutable std::int32_t compared = 0;

    bool operator()(const Value& left, const Value& right) const
    {
        ++compared;
        return left < right;
    }
};

template <typename Value>
bool any_large(const std::vector<Value>& values, std::int32_t& seen)
{
    return std::any_of(values.cbegin(), values.cend(), [&seen](const Value& value) {   //@ R472
        seen += 1;
        return value > 100;
    });
}

template <typename Value>
bool unused(const std::vector<Value>& values, std::int32_t& seen)
{
    return std::any_of(values.cbegin(), values.cend(), [&seen](const Value& value) {
        seen += 1;
        return value > 200;
    });
}

std::int32_t use_all(std::vector<std::int32_t>& values, const std::vector<std::int32_t*>& pointers,
                     std::int32_t& seen)
{
    std::int32_t found = 0;
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), counts_calls));
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), &counts_calls));
    found += static_cast<std::int32_t>(std::count_if(values.begin(), values.end(), clears_value));
    found += static_cast<std::int32_t>(std::count_if(pointers.cbegin(), pointers.cend(), bumps_pointee));
    found += static_cast<std::int32_t>(
        std::count_if(values.cbegin(), values.cend(), counts_typed<std::int32_t>));
    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), [&seen](auto value) {   //@ R472
        ++seen;
        return value > 0;
    }));
    std::sort(values.begin(), values.end(), Counting<std::int32_t>());
    found += any_large(values, seen) ? 1 : 0;

    const auto search = [&seen](const auto& range) {
        return std::any_of(range.cbegin(), range.cend(), [&seen](std::int32_t value) {   //@ R472
            seen = value;
            return value < 0;
        });
    };
    found += search(values) ? 1 : 0;
    return found;
}
} // namespace corpus
