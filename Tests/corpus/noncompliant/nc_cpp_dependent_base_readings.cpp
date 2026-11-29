/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_base_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 non-compliant — MISRA C++:2023 Rule 6.4.3, and the shapes passed over by a
 * reading the user may reverse (R336-d). Each unmarked line below is one, and moves to
 * a marker if the reading is reversed; none of them belongs among the compliant
 * fixtures, which hold only what the guideline's letter allows.
 *
 *   the base's own name   the base's member is its own injected-class-name and the
 *                         name already denotes that class: Vec<T> writes Impl<T>, the
 *                         namespace's template, and Impl<T>'s own name means the same
 *                         template; Wrap<B> writes Unknown, a namespace typedef of the
 *                         class its base derives from, whose own name is that class. A
 *                         class with an ordinary base would mean the same thing by
 *                         either spelling.
 *
 * The marked line is not this: a typedef in the base naming the same type as the
 * namespace's is a second declared entity, and the name was not found in the base --
 * reported though both are int32_t, as the standard reports its own shape. It is also
 * what keeps this file from passing because nothing was read.
 */
#include <cstdint>

namespace corpus
{
template <typename T>
struct Impl
{
    T value;
};

template <typename T>
struct Vec : Impl<T>
{
    explicit Vec(const Impl<T>& other) : Impl<T>(other)
    {
    }

    T copy(const Impl<T>& other) const
    {
        return other.value;
    }
};

struct Unknown
{
    std::int32_t count;
};

typedef struct Unknown Unknown;

template <typename B>
struct Wrap : B
{
    std::int32_t put(const Unknown* item) const
    {
        return (item == nullptr) ? 0 : item->count;
    }
};

struct Iface : Unknown
{
};

using Count = std::int32_t;

template <typename T>
struct Counted
{
    using Count = std::int32_t;
};

template <typename T>
struct Tally : Counted<T>
{
    Count total() const   //@ R336
    {
        return 0;
    }
};

std::int32_t use()
{
    const Impl<std::int32_t> impl{ 1 };
    const Vec<std::int32_t>  vec(impl);
    const Wrap<Iface>        wrap{};
    const Tally<std::int8_t> tally{};

    return vec.copy(impl) + wrap.put(nullptr) + tally.total();
}
} // namespace corpus
