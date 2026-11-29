/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_forwarding_reference_lambda.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 compliant — MISRA C++:2023 Rule 28.6.2 for lambdas: a generic lambda's
 * 'auto &&' forwarded through decltype, a lambda with a template parameter list
 * forwarding through it, a variadic one, an init-capture taking a forwarding reference
 * through std::forward, and the same lambdas in a class template's default member
 * initializer and in a variable template, read once however many instantiations reach
 * them. A lambda's own T && that is not a template of its own is not a forwarding
 * reference, and passing it as it stands is no concern of this guideline.
 */
#include <cstdint>
#include <functional>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string& text);
void take(std::string&& text);
void take_two(const std::string& first, const std::string& second);

inline void lambdas()
{
    const auto generic  = [](auto&& x) { take(std::forward<decltype(x)>(x)); };
    const auto listed   = []<typename U>(U&& u) { take(std::forward<U>(u)); };
    const auto variadic = [](auto&&... xs) { take_two(std::forward<decltype(xs)>(xs)...); };
    std::string text;

    generic(text);
    listed(text);
    variadic(text, text);
}

template <typename T>
auto keep(T&& t)
{
    return [kept = std::forward<T>(t)]() { return kept.size(); };
}

template <typename T>
struct Holder
{
    std::function<void(std::string&)> sink = [](auto&& x) { take(std::forward<decltype(x)>(x)); };
};

template <typename T>
const auto visitor = [](auto&& x) { take(std::forward<decltype(x)>(x)); };

template <typename T>
void plain_parameter(T value)
{
    const auto own = [](std::string&& text) { take(text); };

    own(std::string{});
    static_cast<void>(value);
}

inline void drive()
{
    std::string           text;
    Holder<std::int8_t>   small;
    Holder<std::int16_t>  wide;

    lambdas();
    static_cast<void>(keep(text)());
    small.sink(text);
    wide.sink(text);
    visitor<std::int8_t>(text);
    visitor<std::int16_t>(text);
    plain_parameter(1);
}
} // namespace corpus
