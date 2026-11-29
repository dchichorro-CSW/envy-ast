/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_numeric_assignment.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 (C++ 7.0.6) compliant: assignments and initializations between numeric types the
 * rule permits -- one type in all but name, a narrower named source of the same category
 * and signedness, or an integer constant expression the target can hold.
 *
 * The standard's own compliant shapes, written afresh: an int constant into an unsigned
 * target, a product of unsigned constants into a signed one, constants into a narrow
 * target and into a two-bit field, a user-defined literal, a narrow name into the field,
 * an enumerator and an enumeration variable of a 16-bit fixed type, a float constant, an
 * int constant into a float, and a large integer constant into a float, whose precision
 * may be lost but whose range holds it. A narrow name widened in each initialization
 * form; returning a narrow name, and a narrow sum, which is int already; a case label;
 * sizeof, which is a constant; a library constant of the target's own type; a constant
 * object; and an unscoped enumeration with no fixed type, which is no numeric type.
 *
 * A member of an anonymous union or structure named without 'this->' is an id-expression
 * as any member is (R352-D1), though Clang reaches it through the unnamed member that
 * holds it: inside a class, through a register map's anonymous structure inside an
 * anonymous union, and at namespace and block scope through the unnamed variable an
 * anonymous union declares -- each widened. And a conditional between an unscoped
 * enumeration with a fixed 8-bit unsigned type and that type, or another such
 * enumeration, or a bit-field of the enumeration, is of one type to the rule (the
 * standard's reading of a type, items 3 and 4 of its section on the built-in type rules),
 * though the language promotes both arms to int: neither arm is converted, so Rule 7.0.5
 * (R351) has nothing to say of them, and given back to the enumeration or to an 8-bit
 * unsigned object the conditional converts nothing either.
 */
#include <cstdint>
#include <limits>

namespace corpus
{
    constexpr std::uint8_t operator""_u8(unsigned long long value) //@ R346
    {
        return static_cast<std::uint8_t>(value);
    }

    struct Small
    {
        std::uint32_t b : 2; //@ R404
    };

    enum Colour : std::uint16_t //@ R395
    {
        colour_red,
        colour_green
    };

    enum States //@ R395
    {
        state_enabled,
        state_disabled
    };

    std::int32_t standard_shapes(Small& s, Colour c, std::uint8_t u8, std::int8_t s8)
    {
        std::uint32_t u32 = 0U;
        std::int32_t  s32 = 0;
        float         f32 = 0.0F;

        u32 = 1; //@ R302
        s32 = 4U * 2U; //@ R302
        u8  = 3U; //@ R302
        u8  = 3_u8; //@ R302
        s.b = 2;
        s.b = u8;
        u8  = colour_red;
        u32 = colour_green; //@ R302
        u32 = c; //@ R302
        f32 = 0.0F; //@ R302
        f32 = 1; //@ R302
        f32 = 9999999999; //@ R302
        u8  = state_enabled; //@ R302 R302

        const std::int16_t first{ s8 };
        const std::int16_t second(s8);
        const std::int16_t third = s8;

        switch (s8)
        {
            case 1:
                return s8;

            default:
                break;
        }

        return static_cast<std::int32_t>(u32) + s32 + static_cast<std::int32_t>(f32) + first +
               second + third + (s8 + s8);
    }

    std::uint8_t constants(std::uint64_t u64)
    {
        constexpr std::int32_t kSmall = 5;
        const std::int32_t     size   = sizeof(u64);

        std::uint8_t narrow = std::numeric_limits<std::uint8_t>::max();
        narrow              = kSmall; //@ R302

        static_cast<void>(size);

        return narrow;
    }

    struct Variant
    {
        union //@ R407
        {
            std::int32_t whole;
            float        real;
        };

        std::int64_t as_wide() const
        {
            return whole;
        }

        double as_double() const
        {
            return real;
        }

        std::int64_t initialized() const
        {
            const std::int64_t value = whole;

            return value;
        }
    };

    struct Register
    {
        union //@ R407
        {
            std::uint32_t raw;

            struct
            {
                std::uint32_t low : 16;  //@ R404
                std::uint32_t high : 16; //@ R404
            };
        };

        std::uint64_t value() const
        {
            return raw;
        }

        std::uint32_t low_half() const
        {
            return low;
        }
    };

    static union //@ R407
    {
        std::int32_t shared_whole;
        float        shared_real;
    };

    std::int64_t from_namespace()
    {
        return shared_whole;
    }

    std::int64_t from_block()
    {
        union //@ R407
        {
            std::int32_t local_whole;
            float        local_real;
        };

        local_whole              = 5;
        const std::int64_t value = local_whole;

        return value;
    }

    enum Mode : std::uint8_t //@ R395
    {
        mode_off,
        mode_on,
        mode_auto
    };

    enum Level : std::uint8_t //@ R395
    {
        level_low,
        level_high
    };

    struct Control
    {
        Mode mode : 2; //@ R404
    };

    Mode chosen_mode(bool b, const Control& control, Mode mode, std::uint8_t u8, Level level)
    {
        const Mode         first  = b ? control.mode : mode_auto;
        const Mode         second = b ? control.mode : mode; //@ R302
        const std::uint8_t third  = b ? mode : u8; //@ R302
        const std::uint8_t fourth = b ? mode : level; //@ R302
        const Mode         fifth  = b ? mode : mode_on; //@ R302

        static_cast<void>(second);
        static_cast<void>(third);
        static_cast<void>(fourth);
        static_cast<void>(fifth);

        return b ? control.mode : first;
    }
} // namespace corpus
