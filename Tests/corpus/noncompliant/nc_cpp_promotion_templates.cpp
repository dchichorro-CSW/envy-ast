/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_promotion_templates.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5 in templates. A template's pattern is judged nowhere:
 * an operand there may have a fixed type and a value that depends on a parameter, so the
 * exceptions for a constant cannot be decided, and the instantiations are judged
 * instead, each at the pattern's place, with a message that names no types -- so that
 * the instantiations, in this unit or another, are one finding per operand.
 *
 * A non-type parameter compared with an unsigned operand is a signed constant; where it
 * is instantiated with a negative value it is reported, once, with a note that in one
 * instantiation it is a negative constant (the fidelity review's amendment 2), and where
 * it is instantiated with a non-negative one as well that instantiation is excused by the
 * first exception, so the place still holds one finding. The commonest shape, a
 * signed loop counter against an array bound deduced as std::size_t, is reported once
 * though the pattern spells the bound's type one way and the instantiation another (the
 * feasibility review's amendment 2). And a class template's member instantiated with two
 * narrow unsigned types is one finding per operand, not one per instantiation.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
    template<std::int32_t N>
    bool above(std::uint32_t value)
    {
        return value > N; //@ R351
    }

    template<std::size_t M>
    std::int32_t sum(const std::int32_t (&values)[M])
    {
        std::int32_t total = 0;

        for (std::int32_t index = 0; index < M; ++index) //@ R351 R384
        {
            total += values[index];
        }

        return total;
    }

    template<typename T>
    struct Range
    {
        T low;
        T high;

        bool contains(T value) const
        {
            return (value >= low) && (value <= high); //@ R351 R351 R351 R351
        }
    };

    bool drive(std::uint32_t value, std::uint8_t small, std::uint16_t medium)
    {
        const std::int32_t values[3] = { 1, 2, 3 }; //@ R399
        const Range<std::uint8_t>  narrow{ 1U, 2U };
        const Range<std::uint16_t> wider{ 1U, 2U };

        return above<-1>(value) && above<3>(value) && (sum(values) > 0) &&
               narrow.contains(small) && wider.contains(medium);
    }
} // namespace corpus
