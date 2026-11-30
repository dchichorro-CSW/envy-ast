/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_promotion_other_rules.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5 is asked of numeric operands only. A Boolean, a
 * character and an unscoped enumeration with no fixed underlying type are promoted too,
 * but none of them is a numeric type, and each conversion is already another rule's:
 * Rule 7.0.1 (R347) for the Boolean, Rule 7.0.3 (R349) for the character and Rule
 * 10.2.3 (R396) for the enumeration. So each operand below is one finding, the other
 * rule's, and Rule 7.0.5 adds none -- not for them, nor for the unsigned constant beside
 * them, which the usual arithmetic conversions leave unsigned.
 */
#include <cstdint>

namespace corpus
{
    enum Loose //@ R395
    {
        loose_first,
        loose_second
    };

    std::uint32_t others(bool b, char c, Loose loose)
    {
        std::uint32_t total = 0U;

        total += b + 1U;                                 //@ R347
        total += static_cast<std::uint32_t>(c - '0');    //@ R349 R349
        total += loose + 1U;                             //@ R396

        return total;
    }
} // namespace corpus
