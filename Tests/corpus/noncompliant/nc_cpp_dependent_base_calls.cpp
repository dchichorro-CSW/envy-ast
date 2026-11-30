/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_base_calls.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 non-compliant — MISRA C++:2023 Rule 6.4.3 for calls, and for the friend a class
 * names. Store<T> declares every name below, and Front<T> derives from it, so none of
 * them is searched for in the base where Front is defined:
 *
 *   visit( t)       nothing is visible where Front is defined, and argument-dependent
 *                    lookup finds data::visit when Front is instantiated; a class with
 *                    an ordinary base would have found the member and never asked it;
 *   tally( t)       ordinary lookup finds the namespace's function;
 *   trace()          a using-declaration at namespace scope makes util::trace visible;
 *   flush()          a using-directive in the body makes more::flush visible as though
 *                    it were declared in the namespace around both, so the class scope
 *                    would still have been searched first;
 *   visit( item)    a call whose argument does not depend on T, resolved where Front
 *                    is defined -- argument-dependent lookup among it. The instantiation
 *                    holds the call the definition made, whatever it says of how;
 *   a generic lambda's visit( x ), resolved in the specialization the lambda is called
 *                    with;
 *   friend struct Peer, friend Peer
 *                    a friend is looked up through the class and its bases on the way
 *                    to the namespace, so an ordinary base would have befriended its own
 *                    Peer, where the dependent one leaves it to the namespace's.
 */
#include <cstdint>

namespace corpus
{
namespace data
{
struct Item
{
    std::int32_t value;
};

inline void visit(const Item& item)
{
    static_cast<void>(item);
}
} // namespace data

inline void tally(const data::Item& item)
{
    static_cast<void>(item);
}

namespace util
{
inline void trace()
{
}
} // namespace util

using util::trace;

namespace more
{
inline void flush()
{
}
} // namespace more

struct Peer
{
    std::int32_t id;
};

struct Guest
{
    std::int32_t id;
};

template <typename T>
struct Store
{
    void visit(const T& item) const;
    void tally(const T& item) const;
    void trace() const;
    void flush() const;

    struct Peer
    {
        std::int32_t id;
    };

    struct Guest
    {
        std::int32_t id;
    };
};

template <typename T>
struct Front : Store<T>
{
    friend struct Peer;   //@ R336
    friend Guest;         //@ R336

    data::Item item{};

    void a(const T& t) const
    {
        visit(t);   //@ R336
    }

    void b(const T& t) const
    {
        tally(t);   //@ R336
    }

    void c() const
    {
        trace();   //@ R336
    }

    void d() const
    {
        using namespace more;
        flush();   //@ R336
    }

    void e() const
    {
        visit(item);   //@ R336
    }

    void f(const T& t) const
    {
        const auto each = [](const auto& x) { visit(x); };   //@ R336
        each(t);
    }
};

void use()
{
    const Front<data::Item> front{};
    const data::Item        item{};

    front.a(item);
    front.b(item);
    front.c();
    front.d();
    front.e();
    front.f(item);
}
} // namespace corpus
