/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_promotion_signedness.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5: integral promotion and the usual arithmetic
 * conversions change an operand's signedness. One finding per converted operand, at the
 * operand, judged against the type its operator finally computes in.
 *
 * The standard's own shapes first, written afresh: two narrow unsigned operands added,
 * and the same as a compound assignment; a signed operand compared with an unsigned one;
 * a conditional choosing between two narrow unsigned types; the complement, the negation
 * and a shift of a narrow unsigned operand; and a narrow unsigned operand added to the
 * result of a constexpr function. The last is the standard's 'u8 + fn( 10 )', which its
 * example marks compliant by the first exception: MISRA's own reply on its forum
 * (12-04-2024) corrects the example to 'u32 + fn( 10 )', and the uint8_t operand is
 * promoted to int exactly as in the shapes the same example marks non-compliant. The
 * cast of a narrow sum before a shift is reported three times as MISRA's forum answer of
 * 13-09-2024 says of Rule 7.0.4's own example.
 *
 * Then: a narrow unsigned operand compared with an int constant, which no exception
 * covers -- an unsigned constant is the compliant spelling; a shift count promoted on its
 * own (R351-D4); compound shifts; an unscoped enumeration with a fixed narrow unsigned
 * type, read as that type; a narrow unsigned bit-field; a function template, whose
 * instantiation answers at the pattern's place with a message naming no types; and a class
 * operand converted by its own conversion function to a narrow unsigned type, which is
 * that type when the operator receives it, and is promoted to int.
 */
#include <cstdint>

namespace corpus
{
    constexpr std::int32_t square(std::int32_t value)
    {
        return value * value;
    }

    enum Level : std::uint8_t //@ R395
    {
        level_low,
        level_high
    };

    struct Packed
    {
        std::uint32_t field : 4; //@ R404
    };

    struct Byte
    {
        operator std::uint8_t() const; //@ R419
    };

    template<typename T>
    std::int32_t twice(T value)
    {
        return value + value; //@ R351 R351
    }

    std::int32_t standard_shapes(std::uint8_t u8a, std::uint8_t u8b, std::uint16_t u16a,
                                 std::int32_t s32, std::uint32_t u32, bool b)
    {
        std::int32_t total = 0;

        total += u8a + u8b; //@ R351 R351
        u8a += u8b;         //@ R351 R351

        if (s32 > u32) //@ R351
        {
            total += 1;
        }

        total += b ? u8a : u16a; //@ R351 R351
        total += ~u8a;           //@ R351
        total += -u8a;           //@ R351 R370
        total += u8a << 2;       //@ R351
        total += u8a + square(10); //@ R351

        return total;
    }

    std::int32_t further_shapes(std::uint8_t u8, std::uint8_t other, std::uint16_t u16,
                                std::uint32_t u32, Level level, Packed packed, bool b,
                                const Byte& byte)
    {
        std::int32_t total = byte + 1; //@ R351

        total += u16 * u16; //@ R351 R351

        if (u8 == other) //@ R351 R351
        {
            total += 1;
        }

        if (u8 == 0) //@ R351
        {
            total += 2;
        }

        total += b ? u8 : 0;     //@ R351
        total += +u8;            //@ R351 R371
        u32 <<= u8;              //@ R351
        total += static_cast<std::int32_t>(u32 << u8); //@ R351
        u8 <<= 1;                //@ R351
        u16 += 1;                //@ R351
        total += level + 1;      //@ R351

        if (level == level_high) //@ R351 R351
        {
            total += 4;
        }

        total += packed.field + 1; //@ R351
        packed.field += 1;         //@ R351 R302

        total += twice<std::uint8_t>(u8);
        total += twice<std::uint16_t>(u16);

        total += static_cast<std::int32_t>(static_cast<std::uint16_t>(u8 + u16) << 2); //@ R351 R351 R351

        return total;
    }
} // namespace corpus
