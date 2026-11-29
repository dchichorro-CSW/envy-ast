/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_brace_range_for.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.3.1 (R381).
********************************************************************************
*/

/*
 * R381 non-compliant: a range-based for is an iteration-statement, so Rule 9.3.1
 * applies to its body. This is the one form of the rule that MISRA C has no node
 * for — nothing in chapter 15 will ever visit a CXXForRangeStmt — so it has its
 * own detector rather than riding on R001.
 */
#include <cstdint>
namespace corpus
{
std::int32_t total_of(const std::int32_t (&values)[4])
{
    std::int32_t total = 0;

    for (std::int32_t value : values)                //@ R381
        total = total + value;

    for (std::int32_t value : values)
    {
        total = total + value;
    }

    return total;
}

} // namespace corpus