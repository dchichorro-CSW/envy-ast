/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_iterator_arguments.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, iterators handed to the forms of an
 * algorithm that take no predicate. Each of these forms ends in an iterator the function
 * template declares as a template type parameter of its own, taken by value -- merge's,
 * unique_copy's and the four set operations' output iterator, the start of the second
 * range of the three-argument equal, mismatch and is_permutation -- which is the shape a
 * predicate has. An iterator class of the project that also offers a call operator of
 * the right arity is still no predicate there: a non-const one, and a const one that
 * writes through a pointer it holds, neither of which the library ever calls. The forms
 * taking an execution policy first are the same forms.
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
class PairSink
{
public:
    using iterator_category = std::output_iterator_tag;
    using value_type        = void;
    using difference_type   = std::ptrdiff_t;
    using pointer           = void;
    using reference         = void;

    explicit PairSink(std::vector<std::int32_t>& target) : out(&target)
    {
    }

    PairSink& operator*() &
    {
        return *this;
    }

    PairSink& operator++() &
    {
        return *this;
    }

    PairSink operator++(std::int32_t)
    {
        return *this;
    }

    PairSink& operator=(std::int32_t value) &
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

// A forward iterator over a table, which also offers a counting two-argument lookup.
class TableCursor
{
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type        = std::int32_t;
    using difference_type   = std::ptrdiff_t;
    using pointer           = const std::int32_t*;
    using reference         = const std::int32_t&;

    TableCursor() = default;

    TableCursor(const std::int32_t* start, std::int32_t* counter) : at(start), hits(counter)
    {
    }

    const std::int32_t& operator*() const&
    {
        return *at;
    }

    const std::int32_t& operator*() const&& = delete;

    TableCursor& operator++() &
    {
        ++at;
        return *this;
    }

    TableCursor operator++(std::int32_t)
    {
        TableCursor before = *this;
        ++at;
        return before;
    }

    friend bool operator==(const TableCursor& left, const TableCursor& right)
    {
        return left.at == right.at;
    }

    friend bool operator!=(const TableCursor& left, const TableCursor& right)
    {
        return left.at != right.at;
    }

    std::int32_t operator()(std::int32_t row, std::int32_t column) const
    {
        ++*hits;
        return at[row + column];
    }

private:
    const std::int32_t* at   = nullptr;
    std::int32_t*       hits = nullptr;
};

// The same, handed only to the forms taking an execution policy.
class PolicyCursor
{
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type        = std::int32_t;
    using difference_type   = std::ptrdiff_t;
    using pointer           = const std::int32_t*;
    using reference         = const std::int32_t&;

    PolicyCursor() = default;

    PolicyCursor(const std::int32_t* start, std::int32_t* counter) : at(start), hits(counter)
    {
    }

    const std::int32_t& operator*() const&
    {
        return *at;
    }

    const std::int32_t& operator*() const&& = delete;

    PolicyCursor& operator++() &
    {
        ++at;
        return *this;
    }

    PolicyCursor operator++(std::int32_t)
    {
        PolicyCursor before = *this;
        ++at;
        return before;
    }

    friend bool operator==(const PolicyCursor& left, const PolicyCursor& right)
    {
        return left.at == right.at;
    }

    friend bool operator!=(const PolicyCursor& left, const PolicyCursor& right)
    {
        return left.at != right.at;
    }

    std::int32_t operator()(std::int32_t row, std::int32_t column) const
    {
        ++*hits;
        return at[row + column];
    }

private:
    const std::int32_t* at   = nullptr;
    std::int32_t*       hits = nullptr;
};

// A forward iterator over slots it writes, and also a two-argument callback, for the
// forms taking an execution policy, which want a forward iterator to write to.
class SlotCursor
{
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type        = std::int32_t;
    using difference_type   = std::ptrdiff_t;
    using pointer           = std::int32_t*;
    using reference         = std::int32_t&;

    SlotCursor() = default;

    explicit SlotCursor(std::int32_t* start) : at(start)
    {
    }

    std::int32_t& operator*() const&
    {
        return *at;
    }

    std::int32_t& operator*() const&& = delete;

    SlotCursor& operator++() &
    {
        ++at;
        return *this;
    }

    SlotCursor operator++(std::int32_t)
    {
        SlotCursor before = *this;
        ++at;
        return before;
    }

    friend bool operator==(const SlotCursor& left, const SlotCursor& right)
    {
        return left.at == right.at;
    }

    friend bool operator!=(const SlotCursor& left, const SlotCursor& right)
    {
        return left.at != right.at;
    }

    void operator()(std::int32_t left, std::int32_t right)
    {
        *at = left + right;
    }

private:
    std::int32_t* at = nullptr;
};

void into_a_sink(const std::vector<std::int32_t>& left, const std::vector<std::int32_t>& right,
                 std::vector<std::int32_t>& out)
{
    static_cast<void>(std::merge(left.cbegin(), left.cend(), right.cbegin(), right.cend(), PairSink(out)));
    static_cast<void>(std::unique_copy(left.cbegin(), left.cend(), PairSink(out)));
    static_cast<void>(std::set_union(left.cbegin(), left.cend(), right.cbegin(), right.cend(), PairSink(out)));
    static_cast<void>(
        std::set_intersection(left.cbegin(), left.cend(), right.cbegin(), right.cend(), PairSink(out)));
    static_cast<void>(std::set_difference(left.cbegin(), left.cend(), right.cbegin(), right.cend(), PairSink(out)));
    static_cast<void>(
        std::set_symmetric_difference(left.cbegin(), left.cend(), right.cbegin(), right.cend(), PairSink(out)));
}

bool against_a_table(const std::vector<std::int32_t>& values, const std::int32_t* table, std::int32_t* hits)
{
    const bool same     = std::equal(values.cbegin(), values.cend(), TableCursor(table, hits));
    const bool differs  = std::mismatch(values.cbegin(), values.cend(), TableCursor(table, hits)).first != values.cend();
    const bool permuted = std::is_permutation(values.cbegin(), values.cend(), TableCursor(table, hits));
    return same && differs && permuted;
}

bool with_a_policy(const std::vector<std::int32_t>& left, const std::vector<std::int32_t>& right,
                   const std::int32_t* table, std::int32_t* hits, std::vector<std::int32_t>& out)
{
    out.resize(left.size() + right.size());
    static_cast<void>(std::merge(std::execution::seq, left.cbegin(), left.cend(), right.cbegin(), right.cend(),
                                 SlotCursor(out.data())));
    static_cast<void>(std::unique_copy(std::execution::seq, left.cbegin(), left.cend(), SlotCursor(out.data())));
    const bool same    = std::equal(std::execution::seq, left.cbegin(), left.cend(), PolicyCursor(table, hits));
    const bool differs = std::mismatch(std::execution::seq, left.cbegin(), left.cend(), PolicyCursor(table, hits)).first !=
                         left.cend();
    return same && differs;
}
} // namespace corpus
