/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_eval_order_lambda_body.cpp
* Description: Compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

/*
 * R313 compliant — MISRA C++:2023 Rule 4.6.1 and a lambda written inside an
 * expression. Where the lambda is written only its captures are initialized; its body
 * runs when the lambda is called, and each statement of the body is a full expression
 * of its own. Until 2026-10-18 the body was read as an operand of the expression
 * around it, so a read and a modification two statements apart were reported as
 * unsequenced: an init-capture counted in a mutable predicate (a shape
 * Rule 28.3.1 reports for its own reason), a local the body declares, an
 * object captured by reference and changed in the body, and the same through a
 * capture default — under compound assignment, assignment and a project function
 * template.
 */
#include <algorithm>
#include <cstdint>
#include <vector>

namespace corpus
{
template <typename F>
std::int32_t apply(F function, std::int32_t value)
{
    return function(value);
}

std::int32_t rising(const std::vector<std::int32_t>& values)
{
    std::int32_t found = 0;

    found += static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), [limit = 0](std::int32_t value) mutable { //@ R472
        ++limit;
        return value > limit;
    }));

    return found;
}

std::int32_t local_in_body(const std::vector<std::int32_t>& values)
{
    std::int32_t found = 0;

    found = static_cast<std::int32_t>(std::count_if(values.cbegin(), values.cend(), [](std::int32_t value) { //@ R302
        std::int32_t limit = 0;
        ++limit;
        return value > limit;
    }));

    return found;
}

std::int32_t captured_by_reference(std::int32_t value)
{
    std::int32_t count = 0;
    std::int32_t total = 0;

    total += apply([&count](std::int32_t v) {
        ++count;
        return v + count;
    }, value);

    return total + count;
}

std::int32_t capture_default(std::int32_t value)
{
    std::int32_t count = 0;
    std::int32_t total = 0;

    total = apply([&](std::int32_t v) { //@ R302
        count = v;
        return count + 1;
    }, value);

    return total + count;
}

std::int32_t init_capture_body(std::int32_t value)
{
    std::int32_t total = 0;

    total += apply([step = value](std::int32_t v) mutable {
        step += v;
        return step * 2;
    }, value);

    return total;
}
} // namespace corpus
