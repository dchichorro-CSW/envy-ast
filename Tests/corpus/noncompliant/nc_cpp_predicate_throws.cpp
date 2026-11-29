/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_predicate_throws.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 non-compliant — MISRA C++:2023 Rule 28.3.1, a predicate that raises an exception
 * which leaves it -- the fourth persistent side effect of the standard's glossary, and
 * the reading R472-D1. A throw no try block of the body encloses, in a lambda and in a
 * function; and a rethrow from a handler, which the try block the handler belongs to
 * does not catch.
 *
 * A body declared noexcept cannot let an exception out -- the program terminates
 * instead, which Rule 18.5.1 reports -- and a throw a try block of the body encloses
 * may be caught there; c_cpp_predicate_throws.cpp holds the shapes that are not
 * reported.
 */
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace corpus
{
bool rejects_negative(std::int32_t value)   //@ R472
{
    if (value < 0)
    {
        throw std::invalid_argument("negative");
    }
    return value > 10;
}

bool all_checked(const std::vector<std::int32_t>& values)
{
    const bool by_lambda = std::all_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        if (value == 0)
        {
            throw std::domain_error("zero");
        }
        return value > 0;
    });
    const bool by_function = std::all_of(values.cbegin(), values.cend(), rejects_negative);
    const bool rethrown    = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {   //@ R472
        bool large = false;
        try
        {
            large = value > 1000;
            if (value < -1000)
            {
                throw std::out_of_range("small");
            }
        }
        catch (const std::out_of_range&)
        {
            throw;
        }
        return large;
    });
    return by_lambda && by_function && rethrown;
}
} // namespace corpus
