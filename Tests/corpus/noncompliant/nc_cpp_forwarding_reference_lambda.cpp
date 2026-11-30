/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_forwarding_reference_lambda.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 non-compliant — MISRA C++:2023 Rule 28.6.2 for the forwarding references a
 * generic lambda declares, and for the places a template's code is reached from: a
 * generic lambda whether or not it is ever called, a variadic one, one in an explicit
 * specialization of a function template -- which somebody wrote, and which is read like
 * any other code -- one in a class template's default member initializer and one in a
 * variable template, each reported once however many instantiations reach it; and a
 * constructor template, and an init-capture moving a forwarding reference -- which
 * empties what the caller passed, Rule 28.6.3's as well. So does std::forward given the
 * enclosing template's own T where that is no reference, in the class template's member
 * and the variable template, and Rule 28.6.3 says so of each generic lambda's
 * specialization since those are asked. The explicit specialization is Rule 17.8.1's.
 *
 * C++20, where the Microsoft target reads a template's body whether or not anything
 * instantiates it.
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
    const auto called   = [](auto&& x) { take(x); };              //@ R474
    const auto uncalled = [](auto&& x) { take(x); };              //@ R474
    const auto variadic = [](auto&&... xs) { take_two(xs...); };   //@ R474
    std::string text;

    called(text);
    variadic(text, text);
    static_cast<void>(uncalled);
}

template <typename T>
void special(T value)
{
    static_cast<void>(value);
}

template <>
inline void special<std::int32_t>(std::int32_t value)   //@ R426
{
    const auto each = [](auto&& x) { take(x); };   //@ R474
    std::string text;

    static_cast<void>(value);
    each(text);
}

template <typename T>
struct Holder
{
    std::function<void(std::string&)> sink = [](auto&& x) { take(x); };   //@ R474
};

template <typename T>
const auto visitor = [](auto&& x) { take(x); };   //@ R474

// The class's T is not the lambda's: given it, std::forward hands x on as another
// type. Two instantiations substitute two types for T, and the one finding is the
// template's.
template <typename T>
struct Relay
{
    std::function<void(std::string&)> sink = [](auto&& x) { take(std::forward<T>(x)); };   //@ R474 R475
};

template <typename T>
const auto relay = [](auto&& x) { take(std::forward<T>(x)); };   //@ R474 R475

class Named
{
public:
    template <typename U>
    explicit Named(U&& u)
    {
        init(u);   //@ R474
    }

private:
    void init(const std::string& text);
};

template <typename T>
auto keep(T&& t)
{
    return [c = std::move(t)]() { return c.size(); };   //@ R474 R475
}

inline void drive()
{
    std::string                 text;
    Holder<std::int8_t>         small;
    Holder<std::int16_t>        wide;
    const Named                 named(text);

    special<std::int32_t>(1);
    small.sink(text);
    wide.sink(text);
    visitor<std::int8_t>(text);
    visitor<std::int16_t>(text);
    Relay<std::string>{}.sink(text);
    Relay<std::string&>{}.sink(text);
    relay<std::string>(text);
    relay<std::string&>(text);
    static_cast<void>(keep(text)());
    static_cast<void>(named);
}
} // namespace corpus
