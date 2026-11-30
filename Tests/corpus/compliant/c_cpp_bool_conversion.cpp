/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_bool_conversion.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.1 (R347).
********************************************************************************
*/

/* R347 (7.0.1) compliant: nothing here converts a Boolean to anything.

   Every place the rule reaches is written the way the standard's own example
   writes it — logical operators rather than bitwise ones, an equality comparison
   between two Booleans, and an explicit choice of the numeric values where they
   are genuinely wanted. */
#include <cstdint>

namespace corpus
{
    void takes_an_integer(std::int32_t given);

    std::int32_t decide(bool left, bool right, double scale)
    {
        std::int32_t total = 0;

        if (left && right)
        {
            total += 1;
        }

        if (left || !right)
        {
            total += 2;
        }

        // The equality exception: the promotion here cannot change the answer.
        if (left == right)
        {
            total += 4;
        }

        if (left != right)
        {
            total += 8;
        }

        // Where the numeric values matter, say which they are.
        total += left ? 1 : 0;

        takes_an_integer(right ? 1 : 0);

        const double weighted = scale * (left ? 1.0 : 0.0);

        return total + static_cast<std::int32_t>(weighted);
    }
} // namespace corpus
