/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_uninitialised.cpp
* Description: Compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 compliant — MISRA C++:2023 Rule 11.6.2. Every object here is written
 * before it is read, by one of the routes the rule accepts: an initializer at
 * the declaration, an assignment on every path, or a constructor.
 *
 * Two further cases — an object set on every branch, and one filled in through a
 * pointer — are compliant with this rule and *not* with Rule 11.6.1, which asks
 * for an initializer at the definition. They are asserted in the non-compliant
 * file, carrying only the Rule 11.6.1 marker.
 *
 * The remaining cases are the ones a detector has to get right rather than the
 * first. An object set in both arms of a branch is set whichever arm runs, and
 * an object whose address is handed to a function that fills it in has been
 * written by the time the function returns.
 */
#include <cstdint>
#include <string>

namespace corpus
{
void fill(std::int32_t* out)
{
    *out = 7;
}

std::int32_t initialised_at_declaration()
{
    const std::int32_t value = 42;

    return value;
}

std::size_t default_constructed()
{
    // A class type with a default constructor is initialised by that
    // constructor, so the rule does not apply to it.
    const std::string text;

    return text.size();
}
} // namespace corpus
