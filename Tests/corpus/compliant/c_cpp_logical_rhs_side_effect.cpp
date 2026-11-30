/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_logical_rhs_side_effect.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.14.1 (R375).
********************************************************************************
*/

/*
 * R375 compliant — MISRA C++:2023 Rule 8.14.1, right operands of && and || whose effects
 * do not persist, or that have none: calls of the library's that change nothing (find,
 * count, empty), a modifier on a temporary that ends with the full expression, and an
 * exception a try block of the function encloses: in an ordinary function and in one
 * declared noexcept, in a lambda's own try block, and in a try block inside a handler.
 * An exception raised in the left operand happens whatever the right one does, which is
 * not this rule's question. The library's modifying calls and the exceptions are the
 * readings R472-D1 and R472-D2.
 */
#include <cstdint>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace corpus
{
bool reads(bool enabled, const std::set<std::int32_t>& seen, const std::map<std::int32_t, std::int32_t>& counts,
           std::int32_t value)
{
    const bool known   = enabled && (seen.find(value) != seen.cend());
    const bool counted = enabled || (counts.count(value) == 1U);
    const bool fresh   = enabled && std::vector<std::int32_t>{}.empty();
    return known && counted && fresh;
}

bool temporary(bool enabled, std::int32_t value)
{
    return enabled && std::set<std::int32_t>{}.insert(value).second;
}

bool caught(bool enabled, std::int32_t value)
{
    bool result = false;
    try
    {
        result = enabled && ((value >= 0) ? true : throw std::invalid_argument("negative"));
    }
    catch (...)
    {
        result = false;
    }
    return result;
}

bool cannot_leave(bool enabled, std::int32_t value) noexcept
{
    bool result = false;
    try
    {
        result = enabled || ((value >= 0) ? true : throw std::invalid_argument("negative"));
    }
    catch (...)
    {
        result = false;
    }
    return result;
}

bool raises_on_the_left(bool enabled, std::int32_t value)
{
    return ((value >= 0) ? true : throw std::invalid_argument("negative")) && enabled;
}

bool caught_in_lambda(bool enabled, std::int32_t value)
{
    const auto check = [enabled](std::int32_t candidate) {
        bool result = false;
        try
        {
            result = enabled && ((candidate >= 0) ? true : throw std::invalid_argument("negative"));
        }
        catch (const std::invalid_argument&)
        {
            result = false;
        }
        return result;
    };
    return check(value);
}

bool caught_inside_handler(bool enabled, std::int32_t value)
{
    bool result = false;
    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        result = value > 0;
    }
    catch (const std::invalid_argument&)
    {
        try
        {
            result = enabled && ((value < -1) ? true : throw std::invalid_argument("too negative"));
        }
        catch (const std::invalid_argument&)
        {
            result = false;
        }
    }
    return result;
}
} // namespace corpus
