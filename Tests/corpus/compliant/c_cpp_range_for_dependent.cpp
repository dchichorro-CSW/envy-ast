/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_range_for_dependent.cpp
* Description: Compliant case for MISRA C++:2023 Rule 11.6.1 (R401).
********************************************************************************
*/

//@std c++20
/*
 * R401 compliant — MISRA C++:2023 Rule 11.6.1 and the loop variable of a range-based
 * for statement in a template's pattern. The range initializes that variable element
 * by element, but where the range is dependent Clang builds no initializer for it
 * until the template is instantiated, so the pattern's variable carries none and was
 * read as defined without a value: 'auto &&' over a forwarding reference handed on,
 * 'const auto &' over a reference parameter, the template's own parameter type by
 * value over a temporary of a dependent type — spdlog's bundled fmt writes that one
 * in format.h — and a structured binding, which was reported with an empty name. The
 * last template is one nothing instantiates.
 *
 * C++20, so that every template here is read whether or not it is instantiated: on the
 * Microsoft target C++17 delays parsing them, and a template with no body to read would
 * pass here for that reason alone.
 */
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace corpus
{
void take(const std::string& text);
void take_character(char character);
void take_key(std::int32_t key);

template <typename R>
void by_forwarding_reference(R&& range)
{
    for (auto&& element : std::forward<R>(range))
    {
        take(element);
    }
}

template <typename R>
void by_const_reference(const R& range)
{
    for (const auto& element : range)
    {
        take(element);
    }
}

template <typename C>
void by_value_of_a_dependent_type(const std::basic_string<C>& text)
{
    for (C character : std::basic_string_view<C>{ text })
    {
        take_character(character);
    }
}

template <typename M>
void structured_binding(const M& table)
{
    for (const auto& [key, value] : table)
    {
        take_key(key);
        take(value);
    }
}

template <typename R>
void never_instantiated(const R& range)
{
    for (const auto& element : range)
    {
        take(element);
    }
}

void drive()
{
    std::vector<std::string>                   words;
    const std::string                          text;
    const std::map<std::int32_t, std::string> table;

    by_forwarding_reference(words);
    by_forwarding_reference(std::vector<std::string>{});
    by_const_reference(words);
    by_value_of_a_dependent_type(text);
    structured_binding(table);
}
} // namespace corpus
