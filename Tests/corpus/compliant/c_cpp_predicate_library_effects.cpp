/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_library_effects.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, the library calls the reading R472-D2
 * counts, made where nothing outlives the call: modifiers on a container the predicate
 * declares, insertions into a string stream it declares, and a subscript of a local
 * map. And the calls that change nothing: find, count, size and empty on containers the
 * predicate captures, an element read through a subscript, at and back, and a
 * subscript of a vector, which -- unlike a map's -- inserts nothing.
 */
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace corpus
{
bool local_containers(const std::vector<std::int32_t>& values)
{
    return std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {
        std::vector<std::int32_t> digits;
        digits.push_back(value % 10);
        std::set<std::int32_t> seen;
        static_cast<void>(seen.insert(value));
        std::map<std::int32_t, std::int32_t> counts;
        ++counts[value];
        std::ostringstream text;
        text << value;
        return (digits.size() + seen.size() + counts.size()) > text.str().size();
    });
}

bool reads_only(const std::vector<std::int32_t>& values, const std::set<std::int32_t>& wanted,
                const std::map<std::int32_t, std::int32_t>& limits, const std::vector<std::int32_t>& slots)
{
    return std::any_of(values.cbegin(), values.cend(), [&](std::int32_t value) {
        const bool known  = (wanted.find(value) != wanted.cend()) && (wanted.count(value) == 1U);
        const bool sized  = !slots.empty() && (slots.size() > 2U);
        const bool within = sized && (slots[std::size_t{0U}] < value) && (slots.at(1U) < value) &&
                            (slots.back() < value);
        return known && within && (limits.count(value) == 0U);
    });
}
} // namespace corpus
