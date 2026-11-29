/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_bit_operands.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.4 (R350).
********************************************************************************
*/

/* R350 (7.0.4) compliant: every bitwise and shift operand is unsigned, and every
   constant shift count names a bit the left operand actually has.

   Note the last line of the widening group. The sum of a uint8_t and a uint16_t
   would be a signed int -- integral promotion sees to that before the addition
   happens -- so the operands are converted to the width meant first: that is what
   makes the shift operate on it, and what lets a reader see so without working the
   promotion out. The narrow shift count is converted for the same reason, Rule 7.0.5
   (R351) asking it of a count as of any operand. The standard's own form for this
   rule, a cast of the narrow sum, is compliant here and reported by Rule 7.0.5:
   nc_cpp_bit_operands.cpp holds it. */
#include <cstdint>

namespace corpus
{
    std::uint32_t combine(std::uint32_t left, std::uint32_t right, std::uint8_t narrow,
                          std::uint16_t wider)
    {
        std::uint32_t total = 0U;

        total |= left;
        total &= right;
        total ^= left;

        total += 1U << static_cast<std::uint32_t>(narrow);
        total += 1U << 31;
        total += left >> 4;
        total += ~right;

        total += (static_cast<std::uint32_t>(narrow) + static_cast<std::uint32_t>(wider)) << 2;

        std::uint32_t accumulated = 1U;

        accumulated <<= 3;
        accumulated >>= 1;
        accumulated |= right;

        return total + accumulated;
    }
} // namespace corpus
