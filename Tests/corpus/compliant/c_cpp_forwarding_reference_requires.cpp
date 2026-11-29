/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_forwarding_reference_requires.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 compliant — MISRA C++:2023 Rule 28.6.2 and requirements, which evaluate nothing.
 * The invocable idiom forwards a requires-expression's parameters, which are not a
 * function's and are named only to be asked about; a requires-expression in a concept,
 * in a requires-clause and in an if constexpr hands std::forward an expression that is
 * never evaluated; and a parameter named in a requires-clause is not passed anywhere.
 */
#include <string>
#include <utility>

namespace corpus
{
void take(std::string& text);
void take(std::string&& text);

template <typename X>
X make();

template <typename F, typename... Args>
concept callable_with = requires(F&& f, Args&&... args) {
    std::forward<F>(f)(std::forward<Args>(args)...);
};

template <typename T>
concept takes = requires { take(std::forward<T>(make<T>())); };

template <typename T>
    requires requires { take(std::forward<T>(make<T>())); }
void constrained(T&& t)
{
    if constexpr (requires { take(std::forward<std::string>(make<std::string>())); })
    {
        take(std::forward<T>(t));
    }
}

template <typename T>
void checked(T&& t)
    requires requires { take(t); }
{
    take(std::forward<T>(t));
}

static_assert(callable_with<void (*)(std::string&), std::string&>);
static_assert(takes<std::string>);

inline void drive()
{
    std::string text;

    constrained(text);
    checked(text);
}
} // namespace corpus
