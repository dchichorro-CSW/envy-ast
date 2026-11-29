/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unscoped_enum_value.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.2.3 (R396).
********************************************************************************
*/

/* R396 (10.2.3) compliant.

   Only scoped enumerations here, and that is forced rather than chosen: Rule
   10.2.2 objects to an unscoped enumeration however it is used, so there is no
   way to demonstrate 10.2.3's *permitted* uses of one in a file that reports
   nothing. Those three — comparison against the same enumeration, assignment to
   an integer wide enough for every value it could take, and a switch whose cases
   are all its own enumerators — are asserted in nc_cpp_unscoped_enum_value.cpp
   instead, on lines carrying only 10.2.2's marker.

   What is left to say here is the boundary itself: a scoped enumeration will not
   convert implicitly at all, so the language already enforces what 10.2.3 asks,
   and the rule does not reach it. */
#include <cstdint>

namespace corpus
{
    enum class Level : std::int32_t
    {
        low  = 0,
        high = 1
    };

    enum class Mode : std::uint8_t
    {
        idle    = 0U,
        running = 1U
    };

    void takes_an_integer(std::int32_t given);

    std::int32_t use(Level level, Mode mode)
    {
        std::int32_t total = 0;

        total += static_cast<std::int32_t>(level) + static_cast<std::int32_t>(Level::high);

        takes_an_integer(static_cast<std::int32_t>(mode));

        if (mode == Mode::idle)
        {
            total += 2;
        }

        switch (mode)
        {
            case Mode::idle:
                total += 4;
                break;

            case Mode::running:
                total += 8;
                break;

            default:
                break;
        }

        return total;
    }
} // namespace corpus
