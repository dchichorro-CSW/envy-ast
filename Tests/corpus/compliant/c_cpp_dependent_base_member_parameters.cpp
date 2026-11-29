/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dependent_base_member_parameters.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 compliant — MISRA C++:2023 Rule 6.4.3 and the parameters of a member template.
 * A member function template's parameters, a member class template's, and a generic
 * lambda's are declared inside the class: lookup finds them before it reaches the class
 * scope, so a base's member of the same name would not hide them even were the base an
 * ordinary one. Only the class template's own parameters, and those of the templates
 * around it, are searched for after the bases; those are reported, in
 * nc_cpp_dependent_base_contexts.cpp.
 */
#include <cstdint>

namespace corpus
{
template <typename Q>
struct Names
{
    struct U
    {
        std::int32_t field;
    };

    using V = std::int64_t;
    static const std::int32_t N = 3;
};

template <typename T>
struct Derived : Names<T>
{
    template <typename U>
    U echo(const U& value) const
    {
        const U copy = value;

        return copy;
    }

    template <std::int32_t N>
    std::int32_t count() const
    {
        return N;
    }

    template <typename U>
    struct Inner
    {
        U value;
    };

    template <typename V>
    V lambda(const V& value) const
    {
        const auto twice = [](const auto& item) { return item; };

        return twice(value);
    }
};

std::int32_t use()
{
    const Derived<std::int32_t>                  derived{};
    const Derived<std::int32_t>::Inner<std::int8_t> inner{ 1 };

    return derived.echo(1) + derived.count<2>() + inner.value + derived.lambda(4);
}
} // namespace corpus
