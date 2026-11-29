/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unreachable.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.0.1 (R300).
********************************************************************************
*/

/*
 * R300 compliant — MISRA C++:2023 Rule 0.0.1. Every statement here is reachable,
 * including four that a plain control-flow graph would say are not.
 *
 * The rule's amplification says how its conceptual graph differs from a
 * traditional one, and says why: to avoid crosstalk with Rule 0.0.2, which is
 * the rule that speaks about an invariant controlling expression.
 *
 *   - Both operands of a reachable && or || are considered reachable, even where
 *     a constant left operand means the right can never be evaluated;
 *   - all three operands of a reachable ?: likewise;
 *   - a loop with a constant condition is left by a break, so what follows it is
 *     reachable; and
 *   - the discarded branch of an 'if constexpr' is outside the rule altogether.
 */
#include <cstdint>

namespace corpus
{
bool expensive();

bool short_circuited()
{
    // The right operand can never be evaluated, and the rule still considers it
    // reachable. Rule 0.0.2 is what has something to say about the condition.
    return false && expensive();
}

bool short_circuited_or()
{
    return true || expensive();
}

std::int32_t conditional_operands(bool taken)
{
    return taken ? 1 : 2;
}

std::int32_t left_by_a_break(std::int32_t limit)
{
    while (true)
    {
        if (limit != 0)
        {
            break;
        }
    }

    ++limit;
    return limit;
}

template<typename T>
std::int32_t width_of()
{
    if constexpr (sizeof(T) > 100U)
    {
        return 1;
    }
    else
    {
        return 2;
    }
}

std::int32_t narrow()
{
    return width_of<char>();
}
} // namespace corpus
