/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_promotion_signedness.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 (C++ 7.0.5) compliant: operands whose promotion and usual arithmetic conversions
 * keep their signedness and their type category.
 *
 * The standard's compliant shapes written afresh: a narrow operand converted to the
 * width intended before it is added, also on the right of a compound assignment, whose
 * left side, narrow or not, is then computed in unsigned int and keeps its signedness; a
 * narrow signed operand promoted to int; a narrow unsigned one meeting an unsigned int,
 * whose final type is unsigned; a conditional between two operands of one type, which
 * converts nothing; a subscript, which performs no conversion of its index; an increment,
 * outside the rule; and the complement of an unsigned int. Then operands of one
 * signedness and wider types, an unsigned constant beside a narrow unsigned operand and a
 * narrow unsigned bit-field, an unscoped enumeration with a fixed type of int's width or a
 * signed one, pointer arithmetic, a switch over a narrow operand -- whose condition is no
 * operand of an operator (R351-D7) -- two floating operands, and an overloaded operator,
 * which is a function call, its own body converting explicitly.
 */
#include <cstdint>

namespace corpus
{
    enum Wide : std::uint32_t //@ R395
    {
        wide_first = 1U,
        wide_second = 2U
    };

    enum Small : std::int16_t //@ R395
    {
        small_first,
        small_second
    };

    struct Packed
    {
        std::uint32_t field : 4; //@ R404
    };

    struct Counter
    {
        std::uint8_t value;
    };

    std::uint32_t operator+(const Counter& left, const Counter& right)
    {
        return static_cast<std::uint32_t>(left.value) + static_cast<std::uint32_t>(right.value);
    }

    std::uint32_t standard_shapes(std::uint8_t u8a, std::uint8_t u8b, std::int8_t s8,
                                  std::int32_t s32, std::uint32_t u32, bool b,
                                  const std::uint8_t (&table)[4])
    {
        std::uint32_t total = 0U;

        total += static_cast<std::uint32_t>(u8a) + u8b;
        u8a += static_cast<std::uint32_t>(u8b);
        u32 += static_cast<std::uint32_t>(u8b);
        total += static_cast<std::uint32_t>(s32 * s8);
        total += u32 / u8a;
        total += b ? u8a : u8b;
        total += table[u8a];
        ++u8a;
        u8b++;
        total += ~u32;

        return total;
    }

    std::uint64_t further_shapes(std::int8_t s8, std::int16_t s16, std::int32_t s32,
                                 std::int64_t s64, std::uint32_t u32, std::uint64_t u64,
                                 std::uint8_t u8, Packed packed, Wide wide, Small small,
                                 const std::uint8_t* pointer, float f32, double d64,
                                 const Counter& first, const Counter& second)
    {
        std::uint64_t total = 0U;

        total += static_cast<std::uint64_t>(s8 + s16);
        total += u64 + u32;
        total += static_cast<std::uint64_t>(s64 + s32);

        if (u8 == 0U)
        {
            total += u8 + 1U;
        }

        total += packed.field + 1U;
        total += wide | wide_second;
        total += static_cast<std::uint64_t>(small + 1);

        pointer += u8;
        total += *(pointer + u8);

        switch (u8)
        {
            case 1U:
                total += 1U;
                break;

            default:
                break;
        }

        total += static_cast<std::uint64_t>(f32 + d64);
        total += first + second;

        return total;
    }
} // namespace corpus
