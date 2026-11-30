/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_throws.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, predicates whose exceptions do not leave
 * them (the reading R472-D1): a throw a try block of the body encloses and a handler
 * there catches, a throw in a nested lambda the predicate never calls, and a throw in an
 * operand nothing evaluates. A predicate declared noexcept that throws is not here: the
 * exception cannot leave it, and Rule 18.5.1 is what reports it.
 */
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace corpus
{
bool contained(const std::vector<std::int32_t>& values)
{
    const bool caught = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {
        bool large = false;
        try
        {
            if (value < 0)
            {
                throw std::invalid_argument("negative");
            }
            large = value > 100;
        }
        catch (...)
        {
            large = false;
        }
        return large;
    });
    const bool deferred = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {
        const auto later = [](std::int32_t checked) {
            if (checked < 0)
            {
                throw std::invalid_argument("negative");
            }
            return checked;
        };
        static_cast<void>(later);
        return value > 0;
    });
    const bool unevaluated = std::any_of(values.cbegin(), values.cend(), [](std::int32_t value) {
        return noexcept(throw std::invalid_argument("negative")) && (value > 0);
    });
    return caught && deferred && unevaluated;
}
} // namespace corpus
