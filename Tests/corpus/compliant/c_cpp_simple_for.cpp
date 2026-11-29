/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_simple_for.cpp
* Description: Compliant case for MISRA C++:2023 Rule 9.5.1 (R384).
********************************************************************************
*/

/*
 * R384 compliant — MISRA C++:2023 Rule 9.5.1.
 *
 * A simple legacy for statement: one integer counter declared and initialized in
 * the init-statement, compared to a bound with a relational operator, changed only
 * by an increment or decrement, with nothing in the loop able to reach the
 * counter, the bound or the step.
 *
 * Two cases here are the ones a detector has to get right rather than the obvious
 * one. The bound need not have the counter's type when it is a *constant* the
 * counter's type can hold — which is what makes 'i < arr.size()' acceptable where
 * a comparison against a wider variable is not. And a range-for is not a legacy
 * for statement at all, so the rule does not reach it; the rationale recommends it
 * as the replacement.
 */
#include <array>
#include <cstddef>
#include <cstdint>

namespace corpus
{
void use(std::int32_t value);
void read(const std::int32_t& value);

std::int32_t counted()
{
    std::int32_t total = 0;

    for (std::int32_t i = 0; i < 10; ++i)
    {
        total += i;
    }

    for (std::int32_t i = 10; i > 0; --i)
    {
        use(i);
    }

    // A step of more than one is still an increment by a loop-step.
    for (std::int32_t i = 0; i < 100; i += 2)
    {
        total += i;
    }

    return total;
}

std::int32_t over_an_array()
{
    const std::array<std::int32_t, 10> values{};
    std::int32_t                       total = 0;

    // The bound is a different type from the counter and is still acceptable,
    // because it is a constant expression the counter's type can hold.
    for (auto i = 0U; i < values.size(); ++i)
    {
        total += values[static_cast<std::size_t>(i)];
    }

    // The rule does not reach a range-for, which is what the rationale recommends
    // instead of a legacy loop.
    for (const auto element : values)
    {
        total += element;
    }

    return total;
}

std::int32_t passed_to_const()
{
    std::int32_t total = 0;

    // A const reference cannot change the counter, so it is not an escape.
    for (std::int32_t i = 0; i < 10; ++i)
    {
        read(i);
        total += i;
    }

    return total;
}
} // namespace corpus
