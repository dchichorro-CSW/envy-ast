/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unscoped_enum_value.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.2.3 (R396).
********************************************************************************
*/

/* R396 (10.2.3): the numeric value of an unscoped enumeration with no fixed
   underlying type.

   Both halves of that description carry weight. A *scoped* enumeration will not
   convert implicitly at all, so the language already enforces what the rule asks;
   and an unscoped one with a fixed underlying type has a range the program can
   rely on, which is the whole of the objection. Without one, the implementation
   chooses both the width and the signedness from the enumerators, and arithmetic
   on the value has no portable meaning.

   The permitted uses are the ones that treat the type as what it is — a set of
   named alternatives: comparison against the same enumeration, assignment to an
   integer wide enough for every value it could take, and a switch whose cases are
   all its own enumerators. */
#include <cstdint>

namespace corpus
{
    enum Mode //@ R395
    {
        idle,
        running
    };

    enum Other //@ R395
    {
        spare
    };

    enum Wide //@ R395 R394
    {
        none  = 0,
        every = 70000
    };

    enum class Fixed : std::int8_t
    {
        low,
        high
    };

    // An *unscoped* enumeration with a fixed underlying type. Rule 10.2.2 objects
    // to it being unscoped — which is why 10.2.3's compliant uses have to be
    // asserted here rather than in a marker-free file — but its range is something
    // the program can rely on, so 10.2.3 does not reach it at all.
    enum Sized : std::int32_t //@ R395
    {
        first  = 0,
        second = 1
    };

    void takes_an_integer(std::int32_t given);

    std::int32_t use(Mode mode)
    {
        std::int32_t total = 0;

        // Compliant — the same enumeration on both sides.
        if (mode == idle)
        {
            total += 1;
        }

        if (mode < running)
        {
            total += 2;
        }

        // Compliant — an integer wide enough for every value the narrowest possible
        // underlying type could hold.
        const std::int32_t widened = mode;

        takes_an_integer(mode);

        const Mode copied = mode;

        if (mode == spare) //@ R396 R396
        {
            total += 4;
        }

        total += mode + 1; //@ R396

        total += (mode | running); //@ R396 R396

        // Compliant — int8_t holds every value this enumeration can take.
        const std::int8_t narrowed = mode;

        // Non-compliant — int16_t cannot.
        const std::int16_t truncated = every; //@ R396

        const Mode forced = static_cast<Mode>(0); //@ R396

        switch (mode) //@ R396
        {
            case running:
                total += 8;
                break;

            case spare:
                total += 16;
                break;

            default:
                break;
        }

        // Compliant — every case is an enumerator of the enumeration switched on.
        switch (copied)
        {
            case idle:
                total += 32;
                break;

            case running:
                total += 64;
                break;

            default:
                break;
        }

        // Compliant — a fixed underlying type puts the enumeration outside the rule.
        const Fixed level = Fixed::high;
        total += static_cast<std::int32_t>(level);

        // Compliant — a fixed underlying type, so the numeric value is well defined.
        const Sized sized = second;
        total += sized + 1;
        takes_an_integer(sized);

        // Compliant — discarding a value is not using it, and a cast to void is how
        // an author says the value is deliberately unwanted.
        static_cast<void>(mode);

        // Unevaluated: nothing is computed, so no value is used.
        total += static_cast<std::int32_t>(sizeof(mode + 1));

        return total + widened + narrowed + truncated +
               static_cast<std::int32_t>(forced);
    }
} // namespace corpus
