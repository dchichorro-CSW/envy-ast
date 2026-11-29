/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_exclusions.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1, what is not asked. A try block's handler
 * may read a value set before a call that throws, and the graph has no edge to show it,
 * so an object mentioned in a handler, or declared outside a try block and mentioned in
 * it, is let go. A [[maybe_unused]] object's value at the end of its life, a template
 * whose constexpr if reads a value in one instantiation only, and an infinite loop that
 * keeps its state for the next pass are not reported -- the template instantiated once as
 * well as twice; an assert that is compiled in reads what it tests; and a write a system
 * header's macro makes is not reported, nor a value it overwrites, there being nothing
 * the project could change at that place. Volatile, static and union objects and a constant used as an array
 * bound are in nc_cpp_unnecessary_write_not_tracked.cpp, beside the findings of the
 * rules they break.
 */
#include <cassert>
#include <cstdint>

#include "c_cpp_unnecessary_write_system_macro.h"

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);
void may_throw();
bool tick();

std::int32_t read_in_handler()
{
    std::int32_t state = 0;

    try
    {
        state = 1;
        may_throw();
        state = 2;
        may_throw();
    }
    catch (...)
    {
        return state;
    }

    return state;
}

std::int32_t set_in_try()
{
    std::int32_t state = 0;

    try
    {
        may_throw();
        state = 2;
    }
    catch (...)
    {
        consume(0);
    }

    return state;
}

void maybe_unused_object()
{
    [[maybe_unused]] std::int32_t result = produce(1);
    consume(result);
    result = produce(3);
}

template <typename T>
T constexpr_branch(T value)
{
    T kept = value;

    if constexpr (sizeof(T) > 4U)
    {
        return kept;
    }
    else
    {
        return value;
    }
}

std::int64_t use_constexpr_branch()
{
    return constexpr_branch<std::int64_t>(std::int64_t{ 1 }) +
           static_cast<std::int64_t>(constexpr_branch<std::int32_t>(std::int32_t{ 2 }));
}

template <typename T>
T constexpr_once(T value)
{
    T kept = value;

    if constexpr (sizeof(T) > 4U)
    {
        return kept;
    }
    else
    {
        kept = value + value;
        return kept;
    }
}

std::int32_t use_constexpr_once()
{
    return constexpr_once<std::int32_t>(std::int32_t{ 2 });
}

void last_write_in_system_macro()
{
    std::int32_t state = produce(1);
    consume(state);
    VENDOR_RESET(state);
}

std::int32_t overwrite_in_system_macro()
{
    std::int32_t state = produce(1);
    VENDOR_STORE(state, produce(2));
    return state;
}

void superloop()
{
    std::uint32_t ticks = 0U;

    while (true)
    {
        ticks = ticks + 1U;

        if (tick())
        {
            consume(0);
        }
    }
}

void asserted(std::int32_t expected)
{
    const std::int32_t got = produce(expected);
    assert(got == expected);
}
} // namespace corpus
