/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_bool_conversion.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.1 (R347).
********************************************************************************
*/

/* R347 (7.0.1): a conversion from bool.

   A Boolean does take part in integral promotion, so all of this compiles — and
   almost every occurrence is a mistake. The rationale names the one that matters:
   a bitwise operator written where a logical one was meant. The rule is what
   makes that visible.

   Casting a Boolean to an integer is refused for a different reason: stating
   which values true and false become is clearer than looking up the language's
   answer. */
#include <cstdint>

namespace corpus
{
    struct Flags
    {
        std::uint32_t enabled : 1; //@ R404
        std::uint32_t mode    : 2; //@ R404
    };

    struct Wrapper
    {
        explicit Wrapper(bool given);
    };

    void takes_an_integer(std::int32_t given);

    std::int32_t use(bool left, bool right, double scale, Flags& flags)
    {
        std::int32_t total = 0;

        if (left & right) //@ R347 R347 R348
        {
            total += 1;
        }

        if (left < right) //@ R347 R347
        {
            total += 2;
        }

        if (left == 0) //@ R347
        {
            total += 4;
        }

        const double weighted = scale * static_cast<double>(left ? 1.0 : 0.0);
        const double wrong    = scale * left; //@ R347

        total += static_cast<std::int32_t>(right); //@ R347

        takes_an_integer(left); //@ R347

        switch (left) //@ R347
        {
            case true: //@ R347
                total += 8;
                break;

            default:
                break;
        }

        // Compliant — the equality exception, both operands Boolean.
        if (left == right)
        {
            total += 16;
        }

        if (left != right)
        {
            total += 32;
        }

        // Compliant — no conversion happens at all.
        if (left && right)
        {
            total += 64;
        }

        if (!left)
        {
            total += 128;
        }

        total += left ? 3 : 7;

        // Compliant by exception — a one-bit register field is written this way.
        flags.enabled = left;

        // Compliant by exception — a constructor taking bool, not a conversion.
        const Wrapper held{ right };
        static_cast<void>(held);

        flags.mode = right ? 2U : 0U; //@ R352

        return total + static_cast<std::int32_t>(weighted + wrong);
    }
} // namespace corpus
