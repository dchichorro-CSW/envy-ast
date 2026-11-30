/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_promotion_bit_fields.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 (C++ 7.0.5) compliant: a 24-bit and a 20-bit unsigned field, which the standard
 * reads as a 32-bit unsigned type -- a type integral promotion leaves alone, where the
 * language promotes such a field to int. Every operand below keeps its signedness in the
 * standard's model: the field against a constant the first exception excuses, against a
 * narrower unsigned operand that ends up unsigned int, shifted, complemented, assigned
 * into and chosen by a conditional; and a 20-bit field of a 64-bit type, which is a
 * 32-bit unsigned type too. An expression computed from such a field has the type the
 * standard's reading gives it, unsigned int, wherever it goes next -- an outer operator,
 * and Rule 7.0.6's (R352) assignments: an initialization, an argument of exactly that
 * type and a value passed through an ellipsis, whose promoted type in that reading is
 * its own.
 */
#include <cstdint>

namespace corpus
{
    struct Register
    {
        std::uint32_t address : 24; //@ R404
        std::uint64_t wide : 20;    //@ R404
    };

    void take(std::uint32_t value);
    void log(const char* format, ...);

    std::uint32_t fields(Register& reg, std::uint16_t u16, std::uint8_t u8, bool b)
    {
        std::uint32_t total = 0U;

        total += reg.address + 1;

        if (reg.address == u16)
        {
            total += 1U;
        }

        total += reg.address * u8;
        total += reg.address << 2;
        total += ~reg.address;
        reg.address += 4;
        total += b ? reg.address : 0;
        total += static_cast<std::uint32_t>(reg.wide * 2);

        const std::uint32_t next = reg.address + 1;
        take(reg.address + 1U);
        log("%u", reg.address);

        return total + next;
    }
} // namespace corpus
