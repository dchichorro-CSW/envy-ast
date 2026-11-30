/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lambda_pointer_tests.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 non-compliant — MISRA C++:2023 Rule 7.11.3 where a lambda becomes a pointer to
 * function and the pointer is tested. The standard's own example marks `if ( lam )`
 * non-compliant: a lambda that captures nothing converts to a pointer that is never null,
 * so the test is always true, and whether a call's parentheses were forgotten is what the
 * code does not say. The same conversion feeds a negation, a logical operator and a
 * comparison with a null pointer. The test is invariant as well, and Rule 0.0.2 reports it.
 */
#include <cstdint>

namespace corpus
{
void take_flag(bool flag);

void tests_lambdas(const bool other)
{
    const auto quiet = []() {};

    if (quiet)                              //@ R301 R355
    {
        take_flag(other);
    }

    const bool negated = !quiet;            //@ R355
    const bool both    = other && quiet;    //@ R355
    const bool absent  = quiet == nullptr;  //@ R355

    take_flag(negated);
    take_flag(both);
    take_flag(absent);
}
} // namespace corpus
