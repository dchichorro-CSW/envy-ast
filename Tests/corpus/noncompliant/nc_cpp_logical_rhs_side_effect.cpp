/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_logical_rhs_side_effect.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.14.1 (R375).
********************************************************************************
*/

/*
 * R375 non-compliant — MISRA C++:2023 Rule 8.14.1, the right operand of && or || with a
 * persistent side effect, which then happens on some paths and not on others. An
 * assignment and an increment, as in C; and the two kinds the readings R472-D1 and R472-D2
 * add for both C++ rules alike: a call the library specifies as modifying its object -- a
 * container's modifier, a map's subscript, an insertion into a stream -- or a file,
 * through one of <cstdio>'s output functions; and an exception that leaves the function,
 * raised where no try block of it encloses the operator: under && and under ||, rethrown
 * in a handler -- which is not the try block it belongs to -- and in a lambda's own body,
 * which is the function the lambda's call operator is. In a function declared noexcept the
 * exception cannot leave -- the program terminates, which is Rule 18.5.1's -- and this
 * rule says nothing.
 */
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>

namespace corpus
{
bool plain_writes(bool enabled, std::int32_t& count)
{
    const bool first  = enabled && (++count > 2);   //@ R375
    const bool second = enabled || ((count = 0) == 0);   //@ R375 R377
    return first && second;
}

bool library_writes(bool enabled, std::set<std::int32_t>& seen, std::map<std::int32_t, std::int32_t>& counts,
                    std::int32_t value)
{
    const bool inserted = enabled && seen.insert(value).second;   //@ R375
    const bool counted  = enabled && (counts[value] > 1);   //@ R375
    const bool printed  = enabled || static_cast<bool>(std::cout << value);   //@ R375
    const bool written  = enabled && (std::puts("checked") >= 0);   //@ R375 R477
    return inserted && counted && printed && written;
}

bool raises(bool enabled, std::int32_t value)
{
    return enabled && ((value >= 0) ? true : throw std::invalid_argument("negative"));   //@ R375
}

bool raises_under_or(bool enabled, std::int32_t value)
{
    return enabled || ((value < 0) ? throw std::invalid_argument("negative") : false);   //@ R375
}

bool rethrows(bool enabled, std::int32_t value)
{
    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        return value > 0;
    }
    catch (const std::invalid_argument&)
    {
        return enabled && ((value < -1) ? true : throw);   //@ R375
    }
}

bool raises_in_lambda(bool enabled, std::int32_t value)
{
    const auto check = [enabled](std::int32_t candidate) {
        return enabled && ((candidate >= 0) ? true : throw std::invalid_argument("negative"));   //@ R375
    };
    return check(value);
}

bool terminates(bool enabled, std::int32_t value) noexcept
{
    return enabled && ((value >= 0) ? true : throw std::invalid_argument("negative"));   //@ R433
}
} // namespace corpus
