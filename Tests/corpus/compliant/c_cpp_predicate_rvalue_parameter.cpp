/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_rvalue_parameter.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, a predicate whose parameter is an rvalue
 * reference -- written so, or a forwarding reference the library's call makes one. Over
 * an iterator whose operator* returns by value, the library calls the predicate with a
 * temporary it made for that one call, and changing the temporary in place leaves
 * nothing behind once the call returns: a character normalised before it is compared,
 * through auto&&, through char&& and through a function taking char&&, and a string
 * cleared by one of the library's own modifiers.
 */
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <sstream>
#include <string>

namespace corpus
{
bool lowered_is_c(char&& letter)
{
    letter = (letter == 'C') ? 'c' : letter;
    return letter == 'c';
}

// An input iterator over a fixed list of words, handing each out by value.
class Words
{
public:
    using iterator_category = std::input_iterator_tag;
    using value_type        = std::string;
    using difference_type   = std::ptrdiff_t;
    using pointer           = const std::string*;
    using reference         = std::string;

    explicit Words(std::int32_t start) : index(start)
    {
    }

    std::string operator*() const
    {
        return (index == 0) ? std::string("one") : std::string("two");
    }

    Words& operator++() &
    {
        ++index;
        return *this;
    }

    Words operator++(std::int32_t)
    {
        Words before = *this;
        ++index;
        return before;
    }

    friend bool operator==(const Words& left, const Words& right)
    {
        return left.index == right.index;
    }

    friend bool operator!=(const Words& left, const Words& right)
    {
        return left.index != right.index;
    }

private:
    std::int32_t index;
};

std::ptrdiff_t letters(std::istringstream& in)
{
    const std::ptrdiff_t forwarded = std::count_if(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>(),
                                                   [](auto&& letter) {
                                                       letter = (letter == 'A') ? 'a' : letter;
                                                       return letter == 'a';
                                                   });
    const std::ptrdiff_t declared = std::count_if(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>(),
                                                  [](char&& letter) {
                                                      letter = (letter == 'B') ? 'b' : letter;
                                                      return letter == 'b';
                                                  });
    const std::ptrdiff_t by_name =
        std::count_if(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>(), lowered_is_c);
    return forwarded + declared + by_name;
}

bool any_word_empty()
{
    return std::any_of(Words(0), Words(2), [](std::string&& word) {
        word.clear();
        return word.empty();
    });
}
} // namespace corpus
