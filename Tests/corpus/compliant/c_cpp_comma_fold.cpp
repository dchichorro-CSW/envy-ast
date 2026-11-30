/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_comma_fold.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.19.1 (R378).
********************************************************************************
*/

/*
 * R378 compliant -- MISRA C++:2023 Rule 8.19.1. A comma used as the operator of a fold
 * expression, which the amplification takes out of the rule. An instantiation spells the
 * expanded fold as ordinary comma operators, located at the fold's ellipsis, and every
 * one of them was reported.
 */
#include <cstdint>

namespace corpus
{
void print(std::int32_t value);

template <typename... Values>
void print_all(const Values&... values)
{
    (print(values), ...);
}

void use()
{
    print_all(1, 2, 3);
}
} // namespace corpus
