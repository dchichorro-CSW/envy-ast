/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_promotion_templates.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 (C++ 7.0.5) compliant: templates whose operands are constants in every
 * instantiation. In a template's pattern a non-type parameter, sizeof( T) and a static
 * member computed from T have a fixed type and a value that depends on a parameter, so
 * neither exception can be decided there; the pattern is judged nowhere, and each
 * instantiation, where they are constants, is excused (the fidelity and feasibility
 * reviews' amendments). A default argument and a default member initializer written in
 * terms of a parameter are the same case, and so is an if constexpr over one.
 */
#include <cstdint>

namespace corpus
{
    template<std::int32_t N>
    std::uint32_t add(std::uint32_t value)
    {
        return value + N;
    }

    template<typename T>
    float scaled(float value)
    {
        return value * sizeof(T);
    }

    template<std::int32_t N>
    std::uint32_t with_default(std::uint32_t value = 7U + N)
    {
        return value;
    }

    template<std::int32_t N>
    struct Holder
    {
        std::uint32_t member = 9U + N;
    };

    template<typename T>
    struct Aligned
    {
        static constexpr std::int32_t alignment = alignof(T);

        bool fits(std::uint32_t size) const
        {
            return size > alignment;
        }
    };

    template<std::int32_t N>
    std::uint32_t chosen(std::uint32_t value)
    {
        if constexpr (N > 0U)
        {
            return value;
        }
        else
        {
            return 0U;
        }
    }

    std::uint32_t drive(std::uint32_t value)
    {
        const Holder<2>          holder{};
        const Aligned<double>    aligned{};
        const std::uint32_t      sum    = add<5>(value) + with_default<3>();
        const float              scale  = scaled<std::int32_t>(1.0F);

        return sum + holder.member + (aligned.fits(value) ? 1U : 0U) + chosen<4>(value) +
               static_cast<std::uint32_t>(scale);
    }
} // namespace corpus
