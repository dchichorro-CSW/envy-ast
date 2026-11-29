/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_promotion_exceptions.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 (C++ 7.0.5) compliant by its two exceptions, both about a compile-time constant --
 * the language's constant expression, never "the compiler can fold it".
 *
 * The first: a signed constant that is not negative may become unsigned through the usual
 * arithmetic conversions -- a literal, a const object with a constant initializer, a
 * constexpr function's result (the standard's example as MISRA's forum corrects it,
 * 'u32 + fn( 10 )'), an enumerator of a signed fixed type, and a constant on either side
 * of every arithmetic, relational and conditional operator. The second: an integral
 * constant may become floating, precision lost or not.
 */
#include <cstdint>

namespace corpus
{
    constexpr std::int32_t square(std::int32_t value)
    {
        return value * value;
    }

    enum Tagged : std::int16_t //@ R395
    {
        tagged_first,
        tagged_second
    };

    std::uint64_t first_exception(std::uint32_t u32, std::uint64_t u64, bool b)
    {
        const std::int32_t step  = 5;
        std::uint64_t      total = 0U;

        total += u32 - 1;
        total += u32 + step;
        total += u32 + square(10);
        total += u32 + tagged_second;
        total += b ? u32 : 0;
        total += u64 + 5;
        total += u32 % 3;
        total += 3 - u32;

        if (u32 > 0)
        {
            total += 1U;
        }

        return total;
    }

    float second_exception(float f32, double d64)
    {
        float total = 0.0F;

        total += 1;
        total += 0x100'0001;
        total += f32 + square(10);
        total += f32 * 2;

        if (f32 < 0)
        {
            total += 1.0F;
        }

        total += static_cast<float>(d64 * sizeof(std::int32_t));

        return total;
    }
} // namespace corpus
