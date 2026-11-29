/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_noreturn.cpp
* Description: Compliant case for MISRA C++:2023 Rule 9.6.4 (R389).
********************************************************************************
*/

/*
 * R389 compliant — MISRA C++:2023 Rule 9.6.4. The three ways the standard says a
 * function may honour [[noreturn]]: it throws on every path, it loops forever,
 * or it ends the program.
 *
 * The first is the one a detector has to be told about. Leaving a function by
 * throwing is not a return — the amplification says so — but a control-flow
 * graph gives a throw an edge to the exit block all the same, so without that
 * distinction the compliant case here looks exactly like the non-compliant one.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
[[noreturn]] void always_throws()
{
    throw std::runtime_error("failed");
}

[[noreturn]] void throws_either_way(bool first)
{
    if (first)
    {
        throw std::runtime_error("first");
    }

    throw std::logic_error("second");
}

[[noreturn]] void loops_forever(std::int32_t& counter)
{
    // 'while ( true )' rather than 'for ( ;; )': Rule 9.5.1 asks a legacy for
    // statement to declare and compare a counter, and an endless loop has none —
    // it is a different construct wearing for's syntax.
    while (true)
    {
        ++counter;
    }
}

[[noreturn]] void delegates_to_another()
{
    // A call to a [[noreturn]] function has no outgoing edge, so a function whose
    // every path ends in one never returns either.
    always_throws();
}
} // namespace corpus
