/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_forward_not_forwarding.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 non-compliant — MISRA C++:2023 Rule 28.6.2's second half: std::forward applied
 * to what is not a forwarding reference, or given what does not hand one on as the
 * caller passed it.
 *
 * Not a forwarding reference: a class template's T && parameter -- T is the class's,
 * fixed before the call, so nothing is deduced -- its by-value T, and a by-value pack,
 * which is the delegate's shape; a lambda's T && where T is the function template's
 * around it; a non-template rvalue reference; a template's lvalue reference and by-value
 * parameter; a local; a member of a forwarding reference, in a template and in a generic
 * lambda; and the copy an init-capture made. Where the class's T is an lvalue reference,
 * std::forward<T> is the one cast that does not move, and the guideline still reserves
 * it for forwarding references; the reading is recorded as the user's to reverse, and
 * the message advises the cast rather than std::move.
 *
 * And an 'auto &&' variable, a range-for's element or a structured binding given any
 * type but decltype of its name, or a binding of a structured binding declared by
 * value, whatever it is given: std::forward there is a move written as forward.
 *
 * Given another type: T &, const T, decltype( x) & and decltype(( x )) hand on an
 * lvalue, or a const, whatever the caller passed.
 *
 * by_reference's std::forward<T>( t) moves from what its caller owns where T is not a
 * reference, which is Rule 28.6.3's.
 */
#include <string>
#include <utility>
#include <vector>

namespace corpus
{
void take(std::string& text);
void take(std::string&& text);
void take_view(const std::string& text);

template <typename T>
struct Slot
{
    void put(T&& t)
    {
        take(std::forward<T>(t));   //@ R474
    }
};

template <typename... Args>
struct Delegate
{
    void (*target)(Args...);

    void operator()(Args... args) const
    {
        target(std::forward<Args>(args)...);   //@ R474
    }
};

inline void plain(std::string&& text)
{
    take(std::forward<std::string>(text));   //@ R474
}

template <typename T>
void by_reference(T& t, T value)
{
    take(std::forward<T>(t));       //@ R474 R475
    take(std::forward<T>(value));   //@ R474
}

template <typename T>
void local_value()
{
    T kept{};
    take(std::forward<T>(kept));   //@ R474
}

template <typename T>
struct Courier
{
    void send(T value)
    {
        take(std::forward<T>(value));   //@ R474
    }
};

template <typename T>
void relayed(T&& t)
{
    const auto relay = [](T&& inner) { take(std::forward<T>(inner)); };   //@ R474

    relay(std::forward<T>(t));
}

template <typename P>
void member(P&& pair)
{
    take(std::forward<decltype(pair.first)>(pair.first));   //@ R474
}

inline void member_generic()
{
    const auto each = [](auto&& entry) {
        take(std::forward<std::string>(entry.second));   //@ R474
    };
    std::pair<std::string, std::string> both;

    each(both);
}

inline void bound(std::vector<std::string>& range, std::pair<std::string, std::string> both)
{
    for (auto&& element : range)
    {
        take(std::forward<std::string>(element));   //@ R474
    }

    auto&& whole = range[0U];   //@ R352
    take(std::forward<std::string&&>(whole));   //@ R474

    auto [first, second] = both;
    take(std::forward<decltype(first)>(first));   //@ R474
    take(std::forward<std::string>(second));      //@ R474

    auto&& [left, right] = both;
    take(std::forward<std::string>(left));   //@ R474
    static_cast<void>(right);
}

template <typename T>
void captured(T&& t)
{
    auto run = [copy = std::forward<T>(t)]() mutable { take(std::forward<T>(copy)); };   //@ R474
    run();
}

template <typename T>
void given_other(T&& t)
{
    take_view(std::forward<T&>(t));         //@ R474
    take_view(std::forward<const T>(t));    //@ R474
}

inline void given_decltype()
{
    const auto each = [](auto&& x) {
        take_view(std::forward<decltype(x)&>(x));     //@ R474
        take_view(std::forward<decltype((x))>(x));    //@ R474
    };
    std::string text;

    each(text);
}

inline void target(std::string& text, std::string other)
{
    take(text);
    take(other);
}

inline void drive()
{
    std::string                           text;
    std::pair<std::string, std::string>   both;
    Slot<std::string&>                    slot;
    Courier<std::string&>                 courier;
    std::vector<std::string>              range(1U);   //@ R352
    const Delegate<std::string&, std::string> call{ target };

    slot.put(text);
    call(text, text);
    plain(std::string{});
    by_reference(text, text);
    local_value<std::string>();
    courier.send(text);
    relayed(text);
    member(both);
    member_generic();
    bound(range, both);
    captured(text);
    given_other(text);
    given_decltype();
}
} // namespace corpus
