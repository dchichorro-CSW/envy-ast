/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_reference_parameters.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, a predicate whose parameter is an
 * lvalue reference that is not const, so that what it changes is the caller's: an element
 * of the container the algorithm walks, through auto&&, which the library's call makes an
 * lvalue reference here, through an int32_t& and through a function taking a string by
 * reference and clearing it. And a pointer taken by rvalue reference and never retargeted
 * points where the library's value pointed: what it writes there outlives the call too.
 * An rvalue reference parameter's own object is passed over.
 */
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string>
#include <vector>

namespace corpus
{
bool cleared(std::string& word)   //@ R472
{
    word.clear();
    return word.empty();
}

// An input iterator over an array of integers, handing out each one's address by value.
class Addresses
{
public:
    using iterator_category = std::input_iterator_tag;
    using value_type        = std::int32_t*;
    using difference_type   = std::ptrdiff_t;
    using pointer           = std::int32_t* const*;
    using reference         = std::int32_t*;

    explicit Addresses(std::int32_t* start) : at(start)
    {
    }

    std::int32_t* operator*() const&
    {
        return at;
    }

    std::int32_t* operator*() const&& = delete;

    Addresses& operator++() &
    {
        ++at;
        return *this;
    }

    Addresses operator++(std::int32_t)
    {
        Addresses before = *this;
        ++at;
        return before;
    }

    friend bool operator==(const Addresses& left, const Addresses& right)
    {
        return left.at == right.at;
    }

    friend bool operator!=(const Addresses& left, const Addresses& right)
    {
        return left.at != right.at;
    }

private:
    std::int32_t* at;
};

bool writes_the_caller(std::vector<std::int32_t>& values, std::vector<std::string>& words, std::int32_t* first,
                       std::int32_t* last)
{
    const bool forwarded = std::any_of(values.begin(), values.end(), [](auto&& value) {   //@ R472
        value = 0;
        return value > 0;
    });
    const bool declared = std::any_of(values.begin(), values.end(), [](std::int32_t& value) {   //@ R472
        ++value;
        return value > 0;
    });
    const bool by_name   = std::any_of(words.begin(), words.end(), cleared);
    const bool addressed = std::any_of(Addresses(first), Addresses(last), [](std::int32_t*&& address) {   //@ R472
        *address = 0;
        return address != nullptr;
    });
    return forwarded && declared && by_name && addressed;
}
} // namespace corpus
