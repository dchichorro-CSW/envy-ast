/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_iterator_arguments.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, the forms of merge, unique_copy, the
 * set operations, equal, mismatch and is_permutation that do take a predicate, each given
 * one that changes what outlives the call or whose call operator is not const. These are
 * the forms with one argument more than the forms with none, whose last argument is an
 * iterator: the predicate is still found and judged, with or without an execution policy
 * first, and an iterator class of the project beside it, which also offers a call
 * operator, is not taken for it.
 */
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <execution>
#include <iterator>
#include <vector>

namespace corpus
{
// An output iterator that appends to a vector, and also a two-argument callback.
class Sink
{
public:
    using iterator_category = std::output_iterator_tag;
    using value_type        = void;
    using difference_type   = std::ptrdiff_t;
    using pointer           = void;
    using reference         = void;

    explicit Sink(std::vector<std::int32_t>& target) : out(&target)
    {
    }

    Sink& operator*() &
    {
        return *this;
    }

    Sink& operator++() &
    {
        return *this;
    }

    Sink operator++(std::int32_t)
    {
        return *this;
    }

    Sink& operator=(std::int32_t value) &
    {
        out->push_back(value);
        return *this;
    }

    void operator()(std::int32_t left, std::int32_t right)
    {
        out->push_back(left + right);
    }

private:
    std::vector<std::int32_t>* out;
};

struct Descending   //@ R472
{
    bool operator()(std::int32_t left, std::int32_t right)
    {
        return left > right;
    }
};

std::int32_t compared = 0;   //@ R340

void with_a_sink(const std::vector<std::int32_t>& left, const std::vector<std::int32_t>& right,
                 std::vector<std::int32_t>& out)
{
    static_cast<void>(
        std::merge(left.cbegin(), left.cend(), right.cbegin(), right.cend(), Sink(out), Descending()));
    static_cast<void>(std::unique_copy(left.cbegin(), left.cend(), Sink(out),
                                       [](std::int32_t a, std::int32_t b) {   //@ R472
                                           ++compared;
                                           return a == b;
                                       }));
    static_cast<void>(std::set_intersection(left.cbegin(), left.cend(), right.cbegin(), right.cend(),
                                            Sink(out), [](std::int32_t a, std::int32_t b) {   //@ R472
                                                ++compared;
                                                return a < b;
                                            }));
}

bool against_another_range(const std::vector<std::int32_t>& left, const std::vector<std::int32_t>& right)
{
    const bool same = std::equal(left.cbegin(), left.cend(), right.cbegin(),
                                 [](std::int32_t a, std::int32_t b) {   //@ R472
                                     ++compared;
                                     return a == b;
                                 });
    const bool differs = std::mismatch(left.cbegin(), left.cend(), right.cbegin(), right.cend(),
                                       [](std::int32_t a, std::int32_t b) {   //@ R472
                                           ++compared;
                                           return a == b;
                                       })
                             .first != left.cend();
    const bool permuted = std::is_permutation(left.cbegin(), left.cend(), right.cbegin(),
                                              [](std::int32_t a, std::int32_t b) {   //@ R472
                                                  ++compared;
                                                  return a == b;
                                              });
    return same && differs && permuted;
}

bool with_a_policy(const std::vector<std::int32_t>& left, const std::vector<std::int32_t>& right,
                   std::vector<std::int32_t>& out)
{
    out.resize(left.size() + right.size());
    static_cast<void>(std::merge(std::execution::seq, left.cbegin(), left.cend(), right.cbegin(), right.cend(),
                                 out.begin(), [](std::int32_t a, std::int32_t b) {   //@ R472
                                     ++compared;
                                     return a < b;
                                 }));
    return std::equal(std::execution::seq, left.cbegin(), left.cend(), right.cbegin(),
                      [](std::int32_t a, std::int32_t b) {   //@ R472
                          ++compared;
                          return a == b;
                      });
}
} // namespace corpus
