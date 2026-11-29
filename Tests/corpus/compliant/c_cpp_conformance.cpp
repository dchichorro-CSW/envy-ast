/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_conformance.cpp
* Description: Compliant case for MISRA C++:2023 Rules 4.1.1 and 4.1.2 (R310, R311).
********************************************************************************
*/

/*
 * R310 / R311 compliant — MISRA C++:2023 Rules 4.1.1 and 4.1.2.
 *
 * Standard C++17 throughout, and the two near-misses a detector should not
 * report: a standard attribute is not a vendor extension however much it looks
 * like one, and 'noexcept' is the replacement for the deprecated spelling rather
 * than another form of it.
 */
#include <cstdint>

namespace corpus
{
// A standard attribute, not an extension: the Standard defines this one.
[[nodiscard]] std::int32_t computed(std::int32_t given);

[[noreturn]] void give_up();

std::int32_t plain_expression(std::int32_t given)
{
    return given + 1;
}

// The replacement for 'throw()', and the one that will still be there next
// revision.
void cannot_throw() noexcept;

void may_throw();
} // namespace corpus
