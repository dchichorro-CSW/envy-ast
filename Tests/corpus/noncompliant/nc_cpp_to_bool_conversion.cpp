/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_to_bool_conversion.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.2 (R348).
********************************************************************************
*/

/* R348 (7.0.2): a conversion to bool.

   The conversion reads every non-zero value as true, which is the wrong reading
   for an interface returning a count or a status code — and it is what turns an
   assignment accidentally written as a condition into a test that always passes.
   Wherever a contextual conversion could happen, the expression should already
   have type bool, produced by an explicit test.

   Three exceptions and each is a different shape: a *pointer* tested in a
   condition is idiomatic and permitted, though the same pointer assigned to a
   bool is not; a one-bit bit-field converts either way; and a while-loop whose
   condition is a declaration is excepted, because the compliant alternative
   widens the object's scope. The if-statement gets no such exception — C++17
   gave it an init-statement instead. */
#include <cstdint>

namespace corpus
{
    struct Register
    {
        std::uint32_t ready : 1; //@ R404
    };

    std::int32_t count();

    bool     ready();
    std::int32_t* address();

    std::int32_t drive(std::uint8_t left, std::uint8_t right, const Register& status)
    {
        std::int32_t total = 0;

        if ((left < right) && (left + right)) //@ R348 R351 R351 R351 R351
        {
            total += 1;
        }

        if (left && (left < right)) //@ R348 R351 R351
        {
            total += 2;
        }

        if (!0) //@ R348 R301
        {
            total += 4;
        }

        total += (left ? 1 : 0); //@ R348

        for (std::int32_t x = 10; x; --x) //@ R348 R384
        {
            total += 1;
        }

        if (left) //@ R348
        {
            total += 8;
        }

        // A pointer assigned to a bool is not the excepted shape.
        const bool held = address(); //@ R348

        if (std::int32_t inner = count()) //@ R348
        {
            total += inner;
        }

        // Compliant for R348 -- the comparison already has type bool. Each uint8_t
        // operand is promoted to int, which is Rule 7.0.5's (R351).
        if ((left < right) && (right < left)) //@ R351 R351 R351 R351
        {
            total += 16;
        }

        if (true && (left < right)) //@ R301 R351 R351
        {
            total += 32;
        }

        if (!ready())
        {
            total += 64;
        }

        total += (ready() ? 1 : 0);

        // Compliant by exception — a pointer tested in a condition.
        if (address() != nullptr)
        {
            total += 128;
        }

        if (address())
        {
            total += 256;
        }

        // Compliant by exception — a while whose condition is a declaration.
        while (std::int32_t remaining = count())
        {
            total += remaining;
            break;
        }

        // Compliant — the if-statement's own init-statement, then a real test.
        if (std::int32_t value = count(); value != 0)
        {
            total += value;
        }

        // Compliant by exception — a one-bit register field.
        const bool flag = status.ready;

        return total + (held ? 1 : 0) + (flag ? 1 : 0);
    }
} // namespace corpus
