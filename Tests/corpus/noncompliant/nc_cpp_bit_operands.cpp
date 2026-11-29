/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_bit_operands.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.4 (R350).
********************************************************************************
*/

/* R350 (7.0.4): an operand of a bitwise or shift operator that is not appropriate.

   A bit operation is only guaranteed to mean what it looks like while it stays
   clear of the sign bit. Shifting a signed value left can overflow even when the
   value is positive, right-shifting a negative one is implementation-defined, and
   shifting by a count at or beyond the width of the promoted left operand is
   undefined.

   Every type is read *before* integral promotion, which is the point: the sum of
   a uint8_t and a uint16_t is a signed int, so shifting it is non-compliant even
   though both operands were unsigned. Casting the left operand to the width
   intended is what lets a reader check the line without reasoning about
   promotion.

   The exception is narrow and the examples below sit either side of it: a
   non-negative signed constant shifted by a constant count is permitted while no
   set bit reaches the sign bit. */
#include <cstdint>

namespace corpus
{
    std::uint32_t combine(std::int32_t signed_value, std::uint32_t unsigned_value,
                          std::uint8_t narrow, std::uint16_t wider)
    {
        std::uint32_t total = 0U;

        total |= static_cast<std::uint32_t>(signed_value | signed_value); //@ R350 R350

        total ^= static_cast<std::uint32_t>(signed_value & 1); //@ R350 R350

        total += static_cast<std::uint32_t>(signed_value << 2); //@ R350

        total += static_cast<std::uint32_t>(1 << narrow); //@ R350 R351

        total += static_cast<std::uint32_t>((narrow + wider) << 2); //@ R350 R351 R351

        total += static_cast<std::uint32_t>(2 << 30); //@ R350

        total += static_cast<std::uint32_t>(~signed_value); //@ R350

        total += unsigned_value >> 40; //@ R350

        std::int32_t accumulated = 1;
        accumulated <<= 3; //@ R350

        // Compliant for R350 -- unsigned throughout. The cast of the narrow sum is the
        // standard's own compliant form for this rule, and Rule 7.0.5 (R351) reports its
        // three promotions -- both addends to int, and the cast's uint16_t to int for the
        // shift -- as MISRA's own answer on its forum confirms.
        total |= unsigned_value;
        total += 1U << static_cast<std::uint32_t>(narrow);
        total += 1U << 31;
        total += static_cast<std::uint32_t>(static_cast<std::uint16_t>(narrow + wider) << 2); //@ R351 R351 R351
        total += ~unsigned_value;
        total += unsigned_value >> 4;

        // Compliant by exception — a non-negative signed constant, a constant count,
        // and no set bit reaching the sign bit.
        total += static_cast<std::uint32_t>(1 << 30);
        total += static_cast<std::uint32_t>(1LL << 31);

        return total + static_cast<std::uint32_t>(accumulated);
    }
} // namespace corpus
