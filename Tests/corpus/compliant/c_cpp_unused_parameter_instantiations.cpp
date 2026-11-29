/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unused_parameter_instantiations.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.2.2 (R305).
********************************************************************************
*/

/*
 * R305 compliant — MISRA C++:2023 Rule 0.2.2 asked of each instantiation of a template:
 * a parameter whose use varies between instantiations declared [[maybe_unused]], as the
 * rationale says; a parameter every instantiation reads, whichever 'if constexpr' branch
 * it keeps; a template instantiated only where the branch reading the parameter is kept;
 * and an explicit specialization of a class template, which is written code and asked
 * as itself, reading its own parameters.
 */
#include <cstdint>
#include <type_traits>

namespace corpus
{
template <bool Scaled>
std::int32_t measure(std::int32_t raw, [[maybe_unused]] std::int32_t factor)
{
    std::int32_t result = raw;
    if constexpr (Scaled)
    {
        result = raw * factor;
    }
    return result;
}

template <typename T>
T blend(T whole, T part)
{
    if constexpr (std::is_integral_v<T>)
    {
        return whole + part;
    }
    else
    {
        return (whole + part) / static_cast<T>(2);
    }
}

template <bool Scaled>
std::int32_t scale_only(std::int32_t raw, std::int32_t factor)
{
    std::int32_t result = raw;
    if constexpr (Scaled)
    {
        result = raw * factor;
    }
    return result;
}

template <typename T>
struct Scaler
{
    T apply(T value, T factor)
    {
        return value * factor;
    }
};

template <>
struct Scaler<bool>
{
    bool apply(bool value, bool factor)
    {
        return value && factor;
    }
};

std::int32_t instantiates()
{
    return measure<false>(1, 2) + measure<true>(3, 4) + blend<std::int32_t>(1, 2) +
           static_cast<std::int32_t>(blend<double>(1.0, 2.0)) + scale_only<true>(5, 6) +
           Scaler<std::int32_t>{}.apply(7, 8) + (Scaler<bool>{}.apply(true, false) ? 1 : 0);
}
} // namespace corpus
