/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_switch_structure.cpp
* Description: Compliant case for MISRA C++:2023 Rule 9.4.2 (R383).
********************************************************************************
*/

/*
 * R383 compliant — MISRA C++:2023 Rule 9.4.2. A switch that satisfies all seven
 * clauses, and then the four cases that separate this rule from MISRA C's
 * chapter 16, which it otherwise restates.
 *
 * C Rule 16.3 wants an unconditional break. C++ clause 5 accepts seven
 * terminators — break, continue, return, goto, throw, a call to a [[noreturn]]
 * function, or an explicit [[fallthrough]] — because what the rule is really
 * about is that leaving a branch must be deliberate and visible, not that it
 * must happen one particular way.
 *
 * Two stacked labels with no statement between them are one branch, not two, so
 * nothing falls through there and clause 5 does not apply.
 *
 * A declaration as the init-statement is permitted where an expression is not:
 * it confines the variable to the switch, which is worth the extra step to read.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
[[noreturn]] void give_up();

std::int32_t classify(std::int32_t value)
{
    switch (value)
    {
        case 1:
            return 10;
        case 2:
            throw std::runtime_error("two");
        case 3:
            give_up();
        case 4:
        case 5:
            // Stacked labels with nothing between them are a single branch.
            return 45;
        case 6:
            [[fallthrough]];
        case 7:
            return 67;
        default:
            return 0;
    }
}

std::int32_t declaration_init_statement(std::int32_t value)
{
    switch (const std::int32_t scaled = value * 2; scaled)
    {
        case 2:
            return 1;
        default:
            return 0;
    }
}

std::int32_t default_first(std::int32_t value)
{
    switch (value)
    {
        default:
            return 0;
        case 1:
            return 1;
    }
}

void continues_the_enclosing_loop(std::int32_t limit)
{
    for (std::int32_t i = 0; i < limit; ++i)
    {
        switch (i)
        {
            case 0:
                continue;
            default:
                break;
        }
    }
}
} // namespace corpus
