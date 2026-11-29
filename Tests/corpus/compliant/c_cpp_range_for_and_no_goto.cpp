/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_range_for_and_no_goto.cpp
* Description: Compliant case for MISRA C++:2023 Rules 9.3.1 and 9.6.1 (R381, R386).
********************************************************************************
*/

/*
 * R381 / R386 compliant: a braced range-based for, and a loop restructured so no
 * goto is needed. A simple if with no else-if after it needs no terminating else
 * (Rule 9.4.1 applies to chains), so this file must produce nothing at all.
 */
#include <cstdint>
namespace corpus
{
std::int32_t first_negative(const std::int32_t (&values)[4])
{
    std::int32_t found = -1;
    std::int32_t index = 0;

    for (std::int32_t value : values)
    {
        if (value < 0)
        {
            found = index;
            break;
        }
        ++index;
    }

    if (found < 0)
    {
        found = 0;
    }

    return found;
}

std::int32_t countdown(std::int32_t n)
{
    std::int32_t total = 0;

    while (n > 0)
    {
        total = total + n;
        n     = n - 1;
    }

    return total;
}

} // namespace corpus