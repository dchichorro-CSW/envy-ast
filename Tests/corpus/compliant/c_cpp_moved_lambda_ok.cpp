/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_moved_lambda_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 compliant — MISRA C++:2023 Rule 28.6.3 where an object that may have been moved
 * from is named but not used:
 *
 *   - captured by reference in a lambda, after a move on an earlier pass of a loop or
 *     earlier in the block: binding the reference reads nothing, and the body runs when
 *     the lambda is called -- here only after the object has a value again, or as the
 *     call that gives it one;
 *   - in an operand that is never evaluated -- of decltype, noexcept, sizeof and a
 *     typeid of an object that is not polymorphic -- where neither a move nor a read
 *     happens.
 *
 * Until 2026-10-17 the capture and the reads in a lambda's body were taken to happen
 * where the lambda is written, and a std::move in an operand that is never evaluated
 * counted as a move.
 */
#include <cstdint>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

namespace corpus
{
bool        more();
std::string next();

std::size_t size_after_refill(std::vector<std::string>& out)
{
    std::string s     = next();
    std::size_t total = 0U;

    while (more())
    {
        const auto size_of = [&s]() { return s.size(); };

        s = next();
        total += size_of();
        out.push_back(std::move(s));
    }

    return total;
}

void refill_by_call(std::vector<std::string>& out)
{
    std::string s = next();

    while (more())
    {
        const auto refresh = [&s]() { s = next(); };

        refresh();
        out.push_back(std::move(s));
    }
}

void refill_after_move(std::vector<std::string>& out)
{
    std::string s = next();

    out.push_back(std::move(s));

    const auto refill = [&s]() { s = next(); };

    refill();
    out.push_back(s);
}

std::size_t never_evaluated(std::string s)
{
    using Moved = decltype(std::move(s));

    constexpr bool        quiet = noexcept(std::string(std::move(s)));
    constexpr std::size_t bytes = sizeof(std::string(std::move(s)));
    const std::type_info& kind  = typeid(std::move(s));

    static_cast<void>(kind);
    static_cast<void>(quiet);

    return s.size() + bytes + sizeof(Moved);
}
} // namespace corpus
