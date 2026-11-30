/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_not_a_predicate.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, stateful callables in positions the
 * library clause does not name as a predicate or a comparison: the function of
 * for_each, the operation of transform and of accumulate, and the generator of generate
 * -- each free to keep state. And the overloads of algorithms that take no predicate,
 * where the last argument is an iterator, an output iterator, a value or a searcher: a
 * four-iterator equal, unique_copy into a back_inserter, lower_bound with a value, and
 * search with a std::default_searcher, whose comparison is the library's own.
 */
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iterator>
#include <numeric>
#include <vector>

namespace corpus
{
class Sequence
{
public:
    std::int32_t operator()()
    {
        ++next;
        return next;
    }

private:
    std::int32_t next = 0;
};

std::int32_t stateful_operations(std::vector<std::int32_t>& values)
{
    std::int32_t visited = 0;
    static_cast<void>(
        std::for_each(values.cbegin(), values.cend(), [&visited](std::int32_t value) { visited += value; }));
    std::int32_t changed = 0;
    static_cast<void>(std::transform(values.cbegin(), values.cend(), values.begin(), [&changed](std::int32_t value) {
        ++changed;
        return value * 2;
    }));
    std::generate(values.begin(), values.end(), Sequence());
    std::int32_t steps = 0;
    const std::int32_t total =
        std::accumulate(values.cbegin(), values.cend(), 0, [&steps](std::int32_t sum, std::int32_t value) {
            ++steps;
            return sum + value;
        });
    return visited + changed + steps + total;
}

bool no_predicate(const std::vector<std::int32_t>& values, const std::vector<std::int32_t>& other)
{
    std::vector<std::int32_t> unique_values;
    const bool same = std::equal(values.cbegin(), values.cend(), other.cbegin(), other.cend());
    static_cast<void>(std::unique_copy(values.cbegin(), values.cend(), std::back_inserter(unique_values)));
    const bool found = std::lower_bound(values.cbegin(), values.cend(), 7) != values.cend();
    const std::default_searcher<std::vector<std::int32_t>::const_iterator> searcher(other.cbegin(), other.cend());
    const bool contained = std::search(values.cbegin(), values.cend(), searcher) != values.cend();
    return same && found && contained && !unique_values.empty();
}
} // namespace corpus
