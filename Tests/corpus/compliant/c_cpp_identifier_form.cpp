/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_identifier_form.cpp
* Description: Compliant case for MISRA C++:2023 Rule 5.10.1 (R318).
********************************************************************************
*/

/*
 * R318 compliant — MISRA C++:2023 Rule 5.10.1.
 *
 * Ordinary identifiers, and the four near-misses a detector should not report:
 * a single underscore inside a name is fine (only a *double* one is reserved, and
 * only a *leading* one), a name that merely contains a listed word is not that
 * word, and a namespace whose name begins with the letters 'std' is not namespace
 * std unless the rest is digits.
 */
#include <cstdint>

// A macro name may use upper-case letters, digits and underscore, and nothing else.
#define PERMITTED_NAME 1
#define ALSO_OK_2 2

namespace corpus
{
const std::int32_t single_underscores_are_fine = 0;

class final_decision
{
};

class time_keeper
{
};

using element_size = std::int32_t;

void ordinary_function()
{
}
} // namespace corpus

namespace mystd
{
// Not namespace std, and not stdN either — the rule reserves those exactly.
const std::int32_t held = 0;
} // namespace mystd

namespace stdx
{
// 'stdN' means std followed by digits; a letter does not make it reserved.
const std::int32_t also_held = 0;
} // namespace stdx

namespace corpus
{
const std::int32_t uses_the_macros = PERMITTED_NAME + ALSO_OK_2;
} // namespace corpus
