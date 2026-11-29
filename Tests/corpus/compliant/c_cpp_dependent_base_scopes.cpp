/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dependent_base_scopes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 compliant — MISRA C++:2023 Rule 6.4.3 where lookup stops before it reaches the
 * class scope, and where it never searches the class at all:
 *
 *   'using algo::swap; swap( x, y );'  the block's using-declaration ends ordinary lookup,
 *                    and argument-dependent lookup picks data::swap, though the base has a
 *                    member swap: a class with an ordinary base would choose the same;
 *   a local, a local alias, a parameter, a block-scope extern declaration, and a type
 *                    a block's using-declaration brings in -- written plainly or, for a
 *                    class or an enumeration, elaborated -- all found in the block;
 *   the base-clause, and the leading return type of a member defined outside the class,
 *                    which are looked up outside it.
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

inline void swap(Item& left, Item& right) noexcept
{
    const Item kept = left;
    left            = right;
    right           = kept;
}
} // namespace data

namespace algo
{
template <typename X>
void swap(X& left, X& right) noexcept
{
    const X kept = left;
    left         = right;
    right        = kept;
}
} // namespace algo

namespace lib
{
struct Widget
{
    std::int32_t id;
};

enum class Mode : std::int32_t
{
    on
};

using Count = std::int32_t;
} // namespace lib

using Size = std::int32_t;

template <typename U>
struct Tag
{
    U unit;
};

extern const std::int32_t ticks = 0;

template <typename T>
struct Base
{
    void swap(Base& other) noexcept;
    using Size = std::uint32_t;
    std::int32_t ticks() const;
    std::int32_t count() const;

    struct Widget
    {
        std::int32_t id;
    };

    enum class Mode : std::int32_t
    {
        off
    };

    using Count = std::int64_t;
};

template <typename T>
struct Derived : Base<T>, Tag<Size>
{
    void a(T& x, T& y) const
    {
        using algo::swap;
        swap(x, y);
    }

    std::int32_t b() const
    {
        const std::int32_t count = 0;

        return count;
    }

    std::int64_t c() const
    {
        using Size = std::int64_t;
        const Size s = 0;

        return s;
    }

    std::int32_t d(const std::int32_t count) const
    {
        return count;
    }

    std::int32_t e() const
    {
        extern const std::int32_t ticks;

        return ticks;
    }

    std::int32_t w() const
    {
        using lib::Widget;
        const Widget        plain{};
        const struct Widget elaborated{};

        return plain.id + elaborated.id;
    }

    bool m() const
    {
        using lib::Mode;
        const Mode      plain      = lib::Mode::on;
        const enum Mode elaborated = lib::Mode::on;

        return plain == elaborated;
    }

    lib::Count k() const
    {
        using lib::Count;
        const Count z = 0;

        return z;
    }

    corpus::Size f() const;
};

template <typename T>
Size Derived<T>::f() const
{
    return 0;
}

void use()
{
    const Derived<data::Item> derived{};
    data::Item                x{};
    data::Item                y{};

    derived.a(x, y);
    static_cast<void>(derived.b());
    static_cast<void>(derived.c());
    static_cast<void>(derived.d(1));
    static_cast<void>(derived.e());
    static_cast<void>(derived.w());
    static_cast<void>(derived.m());
    static_cast<void>(derived.k());
    static_cast<void>(derived.f());
}
} // namespace corpus
