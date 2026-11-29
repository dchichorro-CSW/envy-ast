/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_forwarding_reference.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 compliant — MISRA C++:2023 Rule 28.6.2 as the guideline allows it: a forwarding
 * reference handed on through std::forward with its own template parameter -- a pack
 * among them, a callable called through it, a generic lambda's 'auto &&' through
 * decltype, std::forward named through a using-declaration and from the global
 * namespace, and std::forward given T or decltype of the parameter through an alias or a
 * typedef -- and the uses that hand nothing on: a member called on the parameter, the
 * parameter called, a member of it passed, and operands nothing evaluates. Then what is
 * not a forwarding reference passed as it stands: a class template's T && moved, which
 * the guideline does not reach since its T is not deduced, and a template's T & and
 * const T && passed bare.
 *
 * C++20, so that every template here is read whether or not it is instantiated: on the
 * Microsoft target C++17 delays parsing them, and a template with no body to read would
 * pass here for that reason alone.
 */
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string& text);
void take(std::string&& text);
void take_two(const std::string& first, const std::string& second);

template <typename T>
void forwarded(T&& t)
{
    take(std::forward<T>(t));
}

template <typename... Ts>
void forwarded_pack(Ts&&... ts)
{
    take_two(std::forward<Ts>(ts)...);
}

template <typename F, typename... Args>
void invoke(F&& f, Args&&... args)
{
    std::forward<F>(f)(std::forward<Args>(args)...);
}

inline void generic()
{
    const auto each = [](auto&& x) { take(std::forward<decltype(x)>(x)); };
    std::string text;

    each(text);
}

template <typename T>
std::size_t used(T&& t)
{
    return t.size();
}

template <typename F>
void called(F&& f)
{
    f();
}

template <typename P>
void member(P&& pair)
{
    take(std::forward<P>(pair).first);
}

template <typename T>
auto unevaluated(T&& t) noexcept(noexcept(take(t))) -> decltype(take(t))
{
    static_assert(sizeof(t) != 0U, "a complete type");
    using Result = decltype(take(t));

    return static_cast<Result>(take(std::forward<T>(t)));
}

template <typename T>
void through_using(T&& t)
{
    using std::forward;
    take(forward<T>(t));
}

template <typename T>
void from_global(T&& t)
{
    take(::std::forward<T>(t));
}

template <typename T>
void through_alias(T&& t)
{
    using Same = T;
    take(std::forward<Same>(t));
}

template <typename T>
void through_decltype_alias(T&& t)
{
    using Declared = decltype(t);
    using Collapsed = decltype(t)&&;
    take_two(std::forward<Declared>(t), std::forward<Collapsed>(t));
}

inline void generic_alias()
{
    const auto aliased = [](auto&& x) {
        using Declared = decltype(x);
        take(std::forward<Declared>(x));
    };
    const auto typedefed = [](auto&& x) {
        typedef decltype(x) Declared;
        take(std::forward<Declared>(x));
    };
    std::string text;

    aliased(text);
    typedefed(std::string{});
}

template <typename T>
struct Mover
{
    void take_over(T&& owned)
    {
        static_cast<void>(std::move(owned));
    }
};

template <typename T>
void not_forwarding(T& t, const T&& constant)
{
    take_two(t, t);
    take_two(constant, constant);
}

inline void drive()
{
    std::string text;
    Mover<std::string> holder;

    forwarded(text);
    forwarded_pack(text, text);
    invoke(take_two, text, text);
    generic();
    static_cast<void>(used(text));
    called([]() {});
    std::pair<std::string, std::int32_t> pair;
    member(pair);
    unevaluated(text);
    through_using(text);
    from_global(text);
    holder.take_over(std::string{});
    through_alias(text);
    through_decltype_alias(text);
    generic_alias();
    not_forwarding(text, std::string{});
}
} // namespace corpus
