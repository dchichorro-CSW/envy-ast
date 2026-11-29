/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_base_contexts.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 non-compliant — MISRA C++:2023 Rule 6.4.3 in every place inside a class where
 * lookup searches the class scope before the enclosing ones: a data member's type, a
 * template name, a default member initializer, a member function's return type,
 * leading or trailing, an elaborated type in a member's parameter, a lambda, a local
 * class, a member class, a friend defined in the class, a member function template, a
 * base member that is private, the initializer of a static data member defined outside
 * the class, and the body of a member defined there. The leading return type of that
 * member, and the type and qualifier of the static member, precede the name and are
 * looked up outside the class: they are not marked. What follows the name of a member
 * defined outside the class is in the class's scope, but its instantiation carries the
 * declaration the class holds, which is where those names are asked: the out-of-line
 * trailing() and takes() are not marked either.
 *
 * The last two classes are the other two ways a name can be bound outside the class:
 * to a member of the class around it, which lookup reaches after the bases (Inner's
 * g), and to the class template's own parameter, which a member of an ordinary base
 * would hide (Holder's T and N).
 */
#include <cstdint>

namespace corpus
{
inline std::int32_t limit()
{
    return 4;
}

using Wide = std::int64_t;

template <typename U>
struct Box
{
    U value;
};

inline void log()
{
}

inline void hidden()
{
}

struct Widget
{
    std::int32_t id;
};

template <typename T>
struct Base
{
    std::int32_t limit() const;
    using Wide = std::int32_t;

    template <typename U>
    struct Box
    {
        U value;
    };

    void log() const;

    struct Widget
    {
        std::int32_t id;
    };

private:
    void hidden() const;
};

template <typename T>
struct Derived : Base<T>
{
    Wide         field{};                 //@ R336
    Box<T>       held{};                  //@ R336
    std::int32_t initial = limit();       //@ R336
    static const std::int32_t shared;
    Wide         out_of_line() const;     //@ R336
    auto         trailing() const -> Wide;   //@ R336
    void         takes(struct Widget* w) const;   //@ R336

    void lambda() const
    {
        const auto call = []() { log(); };   //@ R336
        call();
    }

    void local() const
    {
        struct Local
        {
            void run() const
            {
                log();   //@ R336
            }
        };

        const Local work{};
        work.run();
    }

    struct Nested
    {
        void run() const
        {
            log();   //@ R336
        }
    };

    friend void touch(const Derived& self)
    {
        static_cast<void>(self);
        log();   //@ R336
    }

    template <typename U>
    void each(const U& item) const
    {
        static_cast<void>(item);
        log();   //@ R336
    }

    void reach() const
    {
        hidden();   //@ R336
    }
};

template <typename T>
const std::int32_t Derived<T>::shared = limit();   //@ R336

template <typename T>
Wide Derived<T>::out_of_line() const
{
    log();   //@ R336

    return 0;
}

template <typename T>
auto Derived<T>::trailing() const -> Wide
{
    return 0;
}

template <typename T>
void Derived<T>::takes(struct Widget* w) const
{
    static_cast<void>(w);
}

inline void g()
{
}

template <typename U>
struct Callable
{
    void g() const;
};

template <typename T>
struct Outer
{
    static void g()
    {
    }

    template <typename U>
    struct Inner : Callable<U>
    {
        void run() const
        {
            g();   //@ R336
        }
    };
};

template <typename Q>
struct Named
{
    using T = std::int64_t;
    static const std::int32_t N = 2;
};

template <typename T, std::int32_t N>
struct Holder : Named<T>
{
    T value{};   //@ R336

    std::int32_t count() const
    {
        return N;   //@ R336
    }
};

void use()
{
    const Derived<std::int32_t> derived{};
    Widget                      widget{};

    static_cast<void>(derived.out_of_line());
    static_cast<void>(derived.trailing());
    derived.takes(&widget);
    derived.lambda();
    derived.local();
    Derived<std::int32_t>::Nested{}.run();
    touch(derived);
    derived.each(1);
    derived.reach();
    static_cast<void>(Derived<std::int32_t>::shared);

    const Outer<std::int32_t>::Inner<std::int16_t> inner{};
    inner.run();

    const Holder<std::int32_t, 3> holder{};
    static_cast<void>(holder.count());
}
} // namespace corpus
