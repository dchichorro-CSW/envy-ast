/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_library_effects.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, a predicate whose persistent side
 * effect is a call of the library's own that the library clause says modifies its object
 * -- the reading R472-D2, built for this rule and Rule 8.14.1 alike. Every other call in
 * a predicate's body is passed over, being the guideline's undecidable half.
 *
 * A container's modifier on a vector, a set and a list captured by reference; the
 * subscript of a map, which inserts the key it is not given, reached through a pointer
 * parameter; a write into an element of a captured vector through its subscript, at and
 * back; an insertion into std::cout; and one of <cstdio>'s output functions, which
 * modifies a file whatever object it is given.
 */
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace corpus
{
bool remembers(const std::vector<std::int32_t>& values, std::vector<std::int32_t>& kept)
{
    return std::any_of(values.cbegin(), values.cend(), [&kept](std::int32_t value) {   //@ R472
        kept.push_back(value);
        return value < 0;
    });
}

bool first_repeat(const std::vector<std::int32_t>& values, std::set<std::int32_t>& seen)
{
    return std::any_of(values.cbegin(), values.cend(), [&seen](std::int32_t value) {   //@ R472
        return !seen.insert(value).second;
    });
}

bool drains(const std::vector<std::int32_t>& values, std::list<std::int32_t>& pending)
{
    return std::all_of(values.cbegin(), values.cend(), [&pending](std::int32_t value) {   //@ R472
        pending.clear();
        return value > 0;
    });
}

bool counts_by_key(const std::vector<std::int32_t>& values, std::map<std::int32_t, std::int32_t>* counts)
{
    return std::none_of(values.cbegin(), values.cend(), [counts](std::int32_t value) {   //@ R472
        ++(*counts)[value];
        return value == 0;
    });
}

bool element_writes(const std::vector<std::int32_t>& values, std::vector<std::int32_t>& slots)
{
    const bool by_subscript = std::any_of(values.cbegin(), values.cend(), [&slots](std::int32_t value) {   //@ R472
        slots[0U] = value;   //@ R352
        return value > 0;
    });
    const bool by_at = std::any_of(values.cbegin(), values.cend(), [&slots](std::int32_t value) {   //@ R472
        slots.at(1U) = value;
        return value > 1;
    });
    const bool by_back = std::any_of(values.cbegin(), values.cend(), [&slots](std::int32_t value) {   //@ R472
        slots.back() = value;
        return value > 2;
    });
    return by_subscript && by_at && by_back;
}

bool traces(const std::vector<std::int32_t>& values)
{
    const bool to_stream = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        std::cout << value;
        return value > 0;
    });
    const bool to_file = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        static_cast<void>(std::puts("tested"));   //@ R477
        return value > 0;
    });
    return to_stream && to_file;
}
} // namespace corpus
