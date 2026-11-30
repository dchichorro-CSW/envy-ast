/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_character_value.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.3 (R349).
********************************************************************************
*/

/* R349 (7.0.3) compliant: characters are treated as characters.

   Where a character has to be classified or compared, the library does it — the
   standard's rationale names <cctype> and std::char_traits, and the compliant
   forms in its example are exactly these. Where an integer is wanted, an integer
   is declared; nothing crosses between the two categories.

   Note the boundary the rule draws: 'signed char' and 'unsigned char' have
   integral category, so arithmetic on them is nothing to do with this rule. */
#include <cctype>
#include <cstdint>
#include <string>

namespace corpus
{
    using Traits = std::char_traits<char>;

    std::int32_t classify(char given)
    {
        std::int32_t total = 0;

        // No conversion at all — the initializer already has character type.
        const char zero = '0';
        const char nine = '9';

        // The equality exception: two operands of the same character type.
        if (given == zero)
        {
            total += 1;
        }

        if (given != nine)
        {
            total += 2;
        }

        // The library answers the ordering question without exposing the value.
        if (!Traits::lt(given, zero) && !Traits::lt(nine, given))
        {
            total += 4;
        }

        if (Traits::eq(given, 'q'))
        {
            total += 8;
        }

        // A switch over a character against character-literal cases is the equality
        // exception written with different syntax — a chain of comparisons between two
        // operands of one character type, where the promotion cannot change the answer.
        switch (given)
        {
            case '0':
                total += 16;
                break;

            case '9':
                total += 32;
                break;

            default:
                break;
        }

        // An unevaluated operand computes nothing, so no value is used.
        total += static_cast<std::int32_t>(sizeof(given));

        // Integral category throughout — the rule does not reach it.
        std::int8_t  small    = 11;
        std::uint8_t unsigned_small = 12U;

        small = static_cast<std::int8_t>(small + 1);
        unsigned_small = static_cast<std::uint8_t>(unsigned_small + 1U);

        return total + small + static_cast<std::int32_t>(unsigned_small);
    }
} // namespace corpus
