/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lambda_pointer_operators.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 non-compliant — MISRA C++:2023 Rule 7.11.3 where a lambda becomes a pointer to
 * function as an operand. The standard's own example marks `auto x = +lam;` non-compliant,
 * as it marks `+f` for a function: unary plus written to force the conversion, on a lambda
 * held in a variable and on one written in place, and two lambdas compared, each converted
 * to the pointer the comparison needs. Unary plus is Rule 8.3.2's as well.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)();

bool same(const Handler left, const Handler right);
void take_flag(bool flag);

bool forced()
{
    const auto quiet = []() {};
    const auto other = []() {};

    const Handler held    = +quiet;         //@ R371 R355
    const Handler inplace = +[]() {};       //@ R371 R355
    const bool    equal   = quiet == other; //@ R355 R355

    take_flag(equal);

    return same(held, inplace);
}
} // namespace corpus
