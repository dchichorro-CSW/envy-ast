/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

//@std c++20
/*
 * R472 — MISRA C++:2023 Rule 28.3.1: the shapes the detector passes over, each a reading
 * or a limit, pinned here unmarked beside one real
 * finding, so that reversing a reading or closing a limit moves a line to a marker
 * rather than deleting a compliant file. Unmarked here means passed over as built, never
 * compliant: several of these are non-compliant by the letter. C++20, so that a template
 * nothing instantiates keeps its body on this target.
 *
 * Unmarked: a class with a const and a non-const call operator that could both serve,
 * between which only the library's own overload resolution decides; a function whose
 * definition is in another unit (R472-D3); the predicate of an unordered container, of
 * qsort, of the ranges algorithms and of std::erase_if, none of which the guideline's
 * three template parameter names cover (R472-D4); a function pointer held in a variable,
 * a std::function and a std::not_fn; a generic lambda whose write is in only some of the
 * bodies the library instantiates; writes through what a call returns -- a class iterator
 * and an element of a tuple-like structured binding; and a predicate handed over, with no
 * dependent argument, in a template nothing instantiates, which is judged nowhere so that
 * whether a target parses such a template does not change the answer. A function declared
 * noexcept that throws cannot let the exception out -- the program terminates instead,
 * which is Rule 18.5.1's question, and Rule 18.5.1 reports it. The same throw in a lambda
 * declared noexcept is kept out of every fixture: Rule 18.5.1 does not yet look into a
 * lambda's body, and an unmarked line here would pin that miss.
 */
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <map>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <unordered_set>
#include <vector>

namespace corpus
{
std::int32_t observed = 0;   //@ R340

struct Either
{
    bool operator()(std::int32_t value)
    {
        return value > 0;
    }
    bool operator()(std::int32_t value) const
    {
        return value > 1;
    }
};

bool elsewhere(std::int32_t value);

struct Hash
{
    std::size_t operator()(std::int32_t value) const
    {
        return static_cast<std::size_t>(value);
    }
};

struct SameNonConst
{
    bool operator()(std::int32_t left, std::int32_t right)
    {
        return left == right;
    }
};

std::unordered_set<std::int32_t, Hash, SameNonConst> buckets;   //@ R340

std::int32_t compare_counting(const void* left, const void* right)
{
    ++observed;
    return (*static_cast<const std::int32_t*>(left) < *static_cast<const std::int32_t*>(right)) ? -1 : 1;   //@ R364 R364
}

bool counting(std::int32_t value)
{
    ++observed;
    return value > 0;
}

bool refuses_negative(std::int32_t value) noexcept
{
    if (value < 0)
    {
        throw std::invalid_argument("negative");   //@ R433
    }
    return value > 0;
}

template <typename Value>
bool never_used(const std::vector<std::int32_t>& values)
{
    return std::any_of(values.cbegin(), values.cend(), counting);
}

bool readings(std::vector<std::int32_t>& values, std::map<std::int32_t, std::int32_t>& table,
              std::vector<std::int32_t>::iterator& cursor)
{
    const bool either    = std::any_of(values.cbegin(), values.cend(), Either());
    const bool elsewhere_used = std::any_of(values.cbegin(), values.cend(), elsewhere);

    std::qsort(values.data(), values.size(), sizeof(std::int32_t), compare_counting);
    const bool ranged = std::ranges::find_if(values, counting) != values.end();
    static_cast<void>(std::erase_if(values, counting));

    bool (*const held)(std::int32_t) = counting;
    const bool by_pointer = std::any_of(values.cbegin(), values.cend(), held);
    const std::function<bool(std::int32_t)> wrapped = counting;
    const bool by_function = std::any_of(values.cbegin(), values.cend(), wrapped);
    const bool negated     = std::any_of(values.cbegin(), values.cend(), std::not_fn(counting));

    std::int32_t seen      = 0;
    const auto   sometimes = [&seen](auto value) {
        if constexpr (std::is_same_v<decltype(value), std::int32_t>)
        {
            ++seen;
        }
        return value > 0;
    };
    const std::vector<double> scaled = { 1.0 };
    const bool partly_int    = std::any_of(values.cbegin(), values.cend(), sometimes);
    const bool partly_double = std::any_of(scaled.cbegin(), scaled.cend(), sometimes);

    const bool through_iterator = std::any_of(values.cbegin(), values.cend(), [&cursor](std::int32_t value) {
        *cursor = value;
        return value > 0;
    });
    const bool through_binding = std::any_of(table.cbegin(), table.cend(), [&table](const auto& entry) {
        auto& [key, stored] = *table.begin();
        stored              = entry.second;
        return key > 0;
    });

    const bool terminates = std::any_of(values.cbegin(), values.cend(), refuses_negative);

    const bool reported = std::any_of(values.cbegin(), values.cend(), [&seen](std::int32_t value) {   //@ R472
        seen = value;
        return value > 0;
    });

    return either && elsewhere_used && ranged && by_pointer && by_function && negated && partly_int &&
           partly_double && through_iterator && through_binding && terminates && reported;
}
} // namespace corpus
