/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_template_shapes.cpp
* Description: Compliant C++ case: template shapes.
********************************************************************************
*/

/*
 * Compliant. Every shape here was reported by a MISRA C++ detector before the
 * spdlog reference build was added, and every one of them is correct code:
 *
 *   R418 (15.1.2)  a defaulted or deleted constructor, which is not user-provided
 *                  and has no member initializer list to write anything in;
 *   R420 (15.1.4)  a member whose own type runs a constructor when the object is
 *                  default-initialized, even though nobody wrote that constructor;
 *   R390 (9.6.5)   a function whose return type is void only after substitution,
 *                  written as a trailing decltype;
 *   R432 (18.4.1)  a defaulted move constructor of a class template, whose
 *                  exception specification Clang has not worked out in the pattern;
 *   R475 (28.6.3)  perfect forwarding, where std::forward yields an lvalue and so
 *                  takes nothing from the caller's object;
 *   R402 (11.6.2)  a local written only through a lambda that captured it by
 *                  reference, inside a template — a *Mandatory* guideline, reported
 *                  on code the compiler itself is silent about;
 *   R392 (10.1.1)  a parameter of a function template, which the guideline excepts
 *                  because the signature may be imposed by an interface the author
 *                  does not control.
 *
 * None of these may produce a finding. The non-compliant companions live in
 * nc_cpp_classes.cpp and nc_cpp_template_shapes.cpp.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
    /* R420 — a member of class type whose default constructor is not
       user-provided but is not trivial either: the member initializer inside
       Counted is what runs, and it runs whether or not anybody wrote the
       constructor out. Asking for a *user-provided* one reported every library
       type held by value. */
    class Counted
    {
    public:
        Counted() = default;

        std::int32_t value() const
        {
            return count;
        }

    private:
        std::int32_t count = 0;
    };

    class Base
    {
    public:
        Base() = default;

        explicit Base(std::int32_t start) : total(start)
        {
        }

        std::int32_t sum() const
        {
            return total;
        }

    protected:
        ~Base() = default;

    private:
        std::int32_t total = 0;
    };

    /* R418 — neither the defaulted nor the deleted constructor is user-provided,
       so neither is asked to name its base; the one that is user-provided names
       it. R420 — the member is left to Counted's own constructor. */
    class Derived : public Base
    {
    public:
        Derived() = default;

        Derived(const Derived& other) = delete;

        Derived& operator=(const Derived& other) & = delete;

        explicit Derived(std::int32_t start) : Base(start)
        {
        }

        ~Derived() = default;

        std::int32_t held() const
        {
            return counted.value();
        }

    private:
        Counted counted;
    };

    void consume(std::int32_t* target);

    /* R390 — the return type is void once T is substituted, and the function
       returns nothing. Reading the pattern's type answers "not void". */
    template <typename T>
    auto forward_to_consume(T* target) -> decltype(consume(target))
    {
        consume(target);
    }

    /* R432 — the defaulted move constructor of a class template. Its exception
       specification is worked out on instantiation, and until then reads as
       "may throw". */
    template <typename T>
    class Movable
    {
    public:
        Movable() = default;

        Movable(Movable&& other) = default;

        Movable(const Movable& other) = default;

        Movable& operator=(Movable&& other) & = default;

        Movable& operator=(const Movable& other) & = default;

        ~Movable() = default;

        T held() const
        {
            return value;
        }

    private:
        T value = T();
    };

    class Holder
    {
    public:
        explicit Holder(std::int32_t start) : kept(start)
        {
        }

        std::int32_t kept;
    };

    /* R475 — perfect forwarding. Where the caller passes an lvalue, Args deduces
       to an lvalue reference and std::forward hands the same lvalue straight
       back, so nothing has been taken from anybody. */
    template <typename... Args>
    Holder make_holder(Args&&... arguments)
    {
        return Holder(std::forward<Args>(arguments)...);
    }

    /* R402 — product and digits are written by the closure before they are read, and
       the closure captured them by reference. Inside an uninstantiated template
       the captures do not exist yet, so a flow analysis run on the pattern sees
       the reads and none of the writes.

       R392 — neither parameter of a function template is asked to be const. */
    template <typename T>
    std::int32_t rounded(T scale, std::int32_t* out)
    {
        std::uint64_t product = 0U;
        std::uint32_t digits  = 0U;

        auto fill = [&product, &digits](std::uint32_t seed)
        {
            product = static_cast<std::uint64_t>(seed) * 3U;
            digits  = static_cast<std::uint32_t>(product >> 8U);
        };

        fill(static_cast<std::uint32_t>(scale));
        *out = static_cast<std::int32_t>(product);

        return static_cast<std::int32_t>(digits);
    }

    std::int32_t exercise(std::int32_t given)
    {
        Derived      derived(given);
        Movable<std::int32_t> movable;
        Movable<std::int32_t> moved(std::move(movable));
        Holder       holder = make_holder(given);
        std::int32_t product = 0;
        std::int32_t total   = 0;

        forward_to_consume<std::int32_t>(&total);
        total = rounded<std::int32_t>(given, &product);

        return ((total + product) + derived.held()) + (holder.kept + moved.held());
    }
} // namespace corpus
