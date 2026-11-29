/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_assignment.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6: an assignment between numeric types that changes
 * what the value is. The built-in '=' and the initialization of a variable, judged by the
 * ordinary clauses: one type in all but name, a narrower named source of the same
 * category and signedness, or an integer constant the target can hold.
 *
 * The standard's own shapes, written afresh: a constant too large for its target, and too
 * large for a two-bit field; a wider value narrowed into the field, and the field passed
 * where the overload chosen takes a wider type; an enumeration of a 16-bit fixed type
 * narrowed; a signed value into an unsigned target; a narrow sum, which is int, assigned
 * back; an integer into a float; and a double constant into a float, which is no integer
 * constant at all.
 *
 * Then the readings of R352-D1, by the letter: a source wider-assigned must be an
 * id-expression, a name, so a member reached through '.', a subscript, a call, a
 * parenthesised name and a computed value are not -- and a bit-field read through '.' is
 * the narrow type the rule reads it as, so 'uint32_t v = s.b' widens it although the
 * language converts nothing (the fidelity review's amendment 3). A reference variable is
 * initialized at the type it refers to (R352-D5).
 *
 * And a conditional between an enumeration with a fixed 8-bit unsigned type and that type
 * is of that type to the rule, though the language promotes both arms to int: given to a
 * 32-bit signed target it changes signedness, as a conditional between two 8-bit unsigned
 * objects does, and as an operand of an operator it is promoted to int, which is Rule
 * 7.0.5's (R351) -- and neither arm is converted on the way.
 */
#include <cstdint>

namespace corpus
{
    struct Small
    {
        std::uint32_t b : 2; //@ R404
    };

    struct Wide
    {
        std::int32_t m32;
    };

    enum Colour : std::uint16_t //@ R395
    {
        colour_red,
        colour_green
    };

    void take(std::uint32_t value);
    void take(std::uint8_t value);

    enum Mode : std::uint8_t //@ R395
    {
        mode_off,
        mode_on
    };

    std::int32_t chosen(bool b, Mode mode, std::uint8_t u8)
    {
        const std::int32_t wide = b ? mode : u8; //@ R352

        return wide + ((b ? mode : u8) + 1); //@ R351
    }

    std::uint32_t field_value(const Small& s)
    {
        return s.b; //@ R352
    }

    std::int64_t standard_shapes(Small& s, Colour c, std::uint8_t u8, std::uint16_t u16,
                                 std::int8_t s8, std::int32_t s32)
    {
        float f32 = 0.0F;

        u8  = 300U;    //@ R352 R302
        s.b = 32U;     //@ R352
        s.b = u16;     //@ R352
        take(s.b);     //@ R352
        u8  = c;       //@ R352 R302
        u8  = s8;      //@ R352 R302
        u8  = u8 + u8; //@ R352 R351 R351
        f32 = s32;     //@ R352 R302
        f32 = 0.0;     //@ R352 R302

        return static_cast<std::int64_t>(f32) + static_cast<std::int64_t>(u8);
    }

    std::int64_t further_shapes(const Small& s, const Wide& obj, const std::int32_t (&table)[2],
                                std::uint16_t u16, std::int32_t s32, float f32)
    {
        std::uint8_t narrow = 0U;
        std::int32_t whole  = 0;
        double       f64    = 0.0;

        narrow = u16;                           //@ R352 R302
        whole  = f32;                           //@ R352 R302
        const std::int64_t sum      = s32 + s32;   //@ R352
        f64                         = f32 * 2.0F;  //@ R352 R302
        const std::uint32_t all     = -1;          //@ R352
        const std::int64_t& bound   = s32 + 1;     //@ R352
        const std::int64_t  member  = obj.m32;     //@ R352
        const std::int64_t  element = table[1];    //@ R352
        const std::int64_t  wrapped = (s32);       //@ R352
        const std::uint32_t read    = s.b;         //@ R352
        const auto          deduced = s.b;         //@ R352
        const auto          capture = [copy = s.b]() { return copy; }; //@ R352

        return sum + bound + member + element + wrapped + static_cast<std::int64_t>(read) +
               static_cast<std::int64_t>(deduced) + static_cast<std::int64_t>(capture()) +
               static_cast<std::int64_t>(narrow) + whole + static_cast<std::int64_t>(f64) +
               static_cast<std::int64_t>(all);
    }
} // namespace corpus
