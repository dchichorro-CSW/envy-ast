/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_to_bool_conversion.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.2 (R348).
********************************************************************************
*/

/* R348 (7.0.2) compliant: every expression that reaches a conversion to bool
   already has type bool, produced by an explicit test.

   The two shapes the rule excepts are here too: a pointer tested directly in a
   condition, and a while-loop whose condition is a declaration. */
#include <cstdint>

namespace corpus
{
    std::int32_t  count();
    bool          ready();
    std::int32_t* address();

    std::int32_t drive(std::uint32_t left, std::uint32_t right)
    {
        std::int32_t total = 0;

        if ((left < right) && (right < left))
        {
            total += 1;
        }

        if (ready() || !ready())
        {
            total += 2;
        }

        total += ready() ? 1 : 0;

        for (std::int32_t x = 0; x < 10; ++x)
        {
            total += 1;
        }

        // Excepted: a pointer tested in a condition.
        if (address())
        {
            total += 4;
        }

        // And the explicit form, which needs no exception.
        const bool present = (address() != nullptr);
        if (present)
        {
            total += 8;
        }

        // Excepted: a while whose condition is a declaration.
        while (std::int32_t remaining = count())
        {
            total += remaining;
            break;
        }

        // The if-statement's own init-statement, then a real test.
        if (std::int32_t value = count(); value != 0)
        {
            total += value;
        }

        return total;
    }
} // namespace corpus
