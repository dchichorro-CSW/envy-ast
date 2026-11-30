/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_ellipsis.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over arguments passed through an ellipsis, each of
 * which must already have the type promotion gives it: an int, an unsigned int, a
 * double. The standard's own shape, a narrow unsigned value given to a variadic logger,
 * then a float, which becomes a double, a narrow signed bit-field, read as an 8-bit type
 * and promoted to int, and an enumeration of a narrow fixed type. The values that already
 * have the promoted type are silent.
 */
#include <cstdint>

namespace corpus
{
    void log(const char* format, ...);

    struct Fields
    {
        std::int16_t small : 5; //@ R404
    };

    enum Code : std::uint8_t //@ R395
    {
        code_first
    };

    void through_ellipsis(std::uint8_t u8, float f32, const Fields& fields, Code code,
                          std::int32_t s32, std::uint32_t u32, double d64)
    {
        log("%u", u8);           //@ R352
        log("%f", f32);          //@ R352
        log("%d", fields.small); //@ R352
        log("%u", code);         //@ R352
        log("%d %u %f", s32, u32, d64);
    }
} // namespace corpus
