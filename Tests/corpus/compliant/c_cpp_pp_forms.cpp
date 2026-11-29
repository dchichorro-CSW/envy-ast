/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_forms.cpp
* Description: Compliant C++ case: preprocessor forms.
********************************************************************************
*/

/*
 * R436 / R438 / R450 / R452 compliant, with a guard for each exception:
 *
 *  - A constexpr function replaces what would have been a function-like macro,
 *    and the one macro that remains is the case Rule 19.0.2 excepts: a function
 *    cannot expand __FILE__ where it is written.
 *
 *    Note the *other* exception 19.0.2 grants cannot appear here. A function-like
 *    macro using # or ## is excepted from 19.0.2 — and reported by 19.3.1, which
 *    advises against those operators. So the only function-like macro a project
 *    following the whole set can write is one expanding __LINE__, __FILE__ or
 *    __func__.
 *  - A macro defined in this file may be released in this file (Rule 19.0.4);
 *    that is the define-use-undef idiom the rule exists to protect.
 *  - No pragma, and no C string handling: the standard string type carries its
 *    own length, so nothing here depends on a terminator being present.
 */
#include <cstdint>
#include <string>

#define WHERE()   __FILE__

#define LOCAL_WIDTH 32
constexpr std::int32_t width = LOCAL_WIDTH;
#undef LOCAL_WIDTH

namespace corpus
{
constexpr std::int32_t square(std::int32_t value)
{
    return value * value;
}

std::size_t length_of(const std::string& text)
{
    return text.size();
}

bool same(const std::string& a, const std::string& b)
{
    return a == b;
}

std::int32_t as_number(const std::string& text)
{
    return std::stoi(text);
}

std::int32_t use_all()
{
    static_cast<void>(WHERE());
    return square(width);
}
} // namespace corpus
