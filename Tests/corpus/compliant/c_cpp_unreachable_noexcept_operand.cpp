/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unreachable_noexcept_operand.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.0.1 (R300).
********************************************************************************
*/

/*
 * R300 compliant — MISRA C++:2023 Rule 0.0.1 and a throw written in the operand of
 * noexcept. Nothing evaluates that operand, but Clang's control-flow graph builds it as
 * though something did, so the throw ended its block and every statement after it read as
 * unreachable — in a function since R300 was built, and in a lambda once lambdas were
 * asked what their bodies do. Clang's own -Wunreachable-code reports the same. A body
 * holding such a throw is passed over now, its graph being wrong past it: the operator as
 * an operand of '&&', its value discarded with statements after it, and the same in a
 * lambda.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
bool combined(std::int32_t value)
{
    return noexcept(throw std::invalid_argument("negative")) && (value > 0);
}

std::int32_t statements_after(std::int32_t value)
{
    std::int32_t result = value;
    static_cast<void>(noexcept(throw std::invalid_argument("negative")));
    result += 1;
    return result;
}

std::int32_t in_a_lambda(std::int32_t value)
{
    auto check = [](std::int32_t item) -> std::int32_t {
        std::int32_t result = item;
        static_cast<void>(noexcept(throw std::invalid_argument("negative")));
        result += 1;
        return result;
    };
    return check(value);
}
} // namespace corpus
