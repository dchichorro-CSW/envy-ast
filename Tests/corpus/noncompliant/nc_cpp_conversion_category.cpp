/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_conversion_category.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5: the usual arithmetic conversions change an
 * operand's type category, an integral operand being computed in a floating type.
 *
 * The standard's own shape, an unsigned operand added into a float, then the same for a
 * signed one, a narrow one, a conditional's arm, a multiplication by a floating constant
 * and a lambda's body. The left side of a compound assignment counts as the left operand
 * of 'a op b', so 'i += 0.5f' reports i, not the constant. Only a compile-time constant is
 * excused -- the second exception -- so an int variable is reported where a literal would
 * not be.
 */
#include <cstdint>

namespace corpus
{
    float category(float f32, double d64, std::int32_t s32, std::int16_t s16,
                   std::uint32_t u32, std::int32_t whole, bool b)
    {
        float total = 0.0F;

        f32 += u32;                             //@ R351
        total += static_cast<float>(d64 * s32); //@ R351
        total += f32 + s16;                     //@ R351
        total += b ? f32 : s32;                 //@ R351
        whole += 0.5F;                          //@ R351
        total += whole * 0.5F;                  //@ R351

        const auto scale = [](std::uint8_t value) { return value * 2.0F; }; //@ R351

        return total + scale(3U);
    }
} // namespace corpus
