/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_invariant_condition.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

/*
 * R301 non-compliant — MISRA C++:2023 Rule 0.0.2. A controlling expression whose
 * value is fixed at compile time. One of the two things it selects between never
 * happens, so either there is dead code or the condition is not the one meant.
 *
 * The C++ rule counts more expressions as controlling than MISRA C's Rule 14.3
 * does, and the three additions are what this fixture is mostly about: a switch
 * condition, the first operand of a conditional operator, and the left operand of
 * && and ||, each of which decides what happens next.
 *
 * The last of those is why Rule 0.0.1 declares both operands of a reachable && or
 * || to be reachable — so that this rule is the one that speaks about a constant
 * left operand, and the two do not report one construct twice.
 */
#include <cstdint>

namespace corpus
{
bool decide();

void statement_conditions()
{
    if (false)                              //@ R301
    {
    }

    while (false)                           //@ R301
    {
    }

    for (; false;)                          //@ R301 R384
    {
    }
}

void operand_conditions(std::int32_t given)
{
    if (decide() && (false && decide()))    //@ R301
    {
    }

    if (decide() || (true || decide()))     //@ R301
    {
    }

    const std::int32_t chosen = true ? 1 : 2;   //@ R301

    static_cast<void>(chosen);
    static_cast<void>(given);
}

void a_constant_switch()
{
    switch (1)                              //@ R301
    {
        case 1:
            break;
        default:
            break;
    }
}
} // namespace corpus
