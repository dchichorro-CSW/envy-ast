/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_promotion_bit_fields.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5 over bit-fields, which the standard reads as the
 * smallest integer type of their signedness that holds every value they can hold.
 *
 * A 4-bit unsigned field is an 8-bit unsigned type, promoted to int like any other. A
 * 24-bit unsigned field is a 32-bit unsigned type, which is not promoted at all -- where
 * the language promotes it to int. So in 'address + s32' it is the int operand that the
 * usual arithmetic conversions make unsigned, and not the field; and in the shape of
 * Dear ImGui's 'MetricsTotalSurface += r->w * r->h' the two narrow operands are promoted
 * to int and their product made unsigned, while the 26-bit field converts nothing (the
 * fidelity review's amendment 1). And an expression computed from such a field is
 * unsigned int to Rule 7.0.6 (R352) too, so initializing a signed variable from it
 * changes its signedness, where the language's int would not.
 */
#include <cstdint>

namespace corpus
{
    struct Register
    {
        std::uint32_t address : 24; //@ R404
        std::uint32_t small : 4;    //@ R404
    };

    struct Extent
    {
        std::uint16_t w;
        std::uint16_t h;
    };

    struct Totals
    {
        std::uint32_t surface : 26; //@ R404
    };

    std::uint32_t fields(Register& reg, Totals& totals, const Extent& r, std::int32_t s32)
    {
        std::uint32_t total = 0U;

        total += reg.address + s32;                   //@ R351
        reg.address += s32;                           //@ R351
        total += static_cast<std::uint32_t>(reg.small + 1); //@ R351
        totals.surface += r.w * r.h;                  //@ R351 R351 R351

        const std::int32_t next = reg.address + 1;    //@ R352

        return total + static_cast<std::uint32_t>(next);
    }
} // namespace corpus
