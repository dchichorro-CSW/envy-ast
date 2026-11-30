/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_brace_iteration.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.3.1 (R381).
********************************************************************************
*/

/*
 * R381 non-compliant: the body of an iteration-statement is not a compound
 * statement, in each of the three legacy loop forms.
 */
#include <cstdint>
namespace corpus
{
std::int32_t sum_to(std::int32_t limit)
{
    std::int32_t total = 0;
    std::int32_t i     = 0;

    for (i = 0; i < limit; ++i)             //@ R381 R384 R302
        total = total + i;

    while (total > 100)                     //@ R381
        total = total - 100;

    do                                      //@ R381
        total = total + 1;
    while (total < 0);

    return total;
}

} // namespace corpus