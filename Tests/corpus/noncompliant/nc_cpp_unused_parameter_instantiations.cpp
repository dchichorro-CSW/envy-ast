/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unused_parameter_instantiations.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.2.2 (R305).
********************************************************************************
*/

/*
 * R305 non-compliant — MISRA C++:2023 Rule 0.2.2 asked of each instantiation of a
 * template, which is the standard's own reading: its example calls a parameter that only
 * an 'if constexpr' branch reads non-compliant for the instantiation that discards the
 * branch, and the rationale names a parameter whose use varies between instantiations as
 * one to declare [[maybe_unused]]. Once taken for a false positive and
 * corrected; pinned here so that the reading is not taken back. A
 * parameter only the discarded branch reads, in a function template and in a member of a
 * class template, one that each of two instantiations leaves unread in turn, and a pack an
 * instantiation never reads.
 */
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace corpus
{
template <bool Scaled>
std::int32_t measure(std::int32_t raw, std::int32_t factor) //@ R305
{
    std::int32_t result = raw;
    if constexpr (Scaled)
    {
        result = raw * factor;
    }
    return result;
}

template <typename T>
T choose(T whole, T part) //@ R305 R305
{
    if constexpr (std::is_integral_v<T>)
    {
        return whole;
    }
    else
    {
        return part;
    }
}

template <typename T>
struct Converter
{
    T apply(T whole, T fraction) //@ R305
    {
        if constexpr (std::is_integral_v<T>)
        {
            return whole;
        }
        else
        {
            return whole + fraction;
        }
    }
};

template <typename... Ts>
std::size_t arity(Ts... items) //@ R305
{
    return sizeof...(Ts);
}

std::int32_t instantiates()
{
    Converter<std::int32_t> converter;
    const std::int32_t      chosen = choose<std::int32_t>(1, 2) +
                                static_cast<std::int32_t>(choose<double>(1.0, 2.0));

    return measure<false>(1, 2) + measure<true>(3, 4) + chosen + converter.apply(5, 6) +
           static_cast<std::int32_t>(arity(7, 8));
}
} // namespace corpus
