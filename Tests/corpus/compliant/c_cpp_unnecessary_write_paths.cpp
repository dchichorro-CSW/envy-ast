/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_paths.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1, values some path goes on to use: observed
 * on one path only; read on the next pass of a loop; written on a loop's last pass, and
 * after a break or the loop's own end into the function's end, where the loop clause
 * takes an object observed in the loop as observed; a loop that may run no pass at all;
 * condition variables; a switch falling through into an update; a member written beside
 * one that is read, and before the whole object is copied; and a loop never entered
 * because its first test fails. Leaving a loop by goto is in
 * nc_cpp_unnecessary_write_loops.cpp, a goto being a finding of its own; an assignment
 * whose value is used, a chained assignment and arrays are in
 * nc_cpp_unnecessary_write_readings.cpp and nc_cpp_unnecessary_write_not_tracked.cpp,
 * beside the findings of the rules those shapes break.
 */
#include <cstdint>

namespace corpus
{
struct Pair
{
    std::int32_t a;
    std::int32_t b;
};

std::int32_t produce(std::int32_t seed);
bool decide();
void consume(std::int32_t value);

std::int32_t observed_on_one_path(bool choose)
{
    std::int32_t fallback = 4;

    if (choose)
    {
        return produce(1);
    }

    return fallback;
}

void read_next_pass(std::int32_t limit)
{
    std::int32_t previous = 0;

    for (std::int32_t index = 0; index < limit; ++index)
    {
        consume(previous);
        previous = index;
    }
}

std::int32_t written_before_break()
{
    std::int32_t state = 0;

    while (decide())
    {
        consume(state);

        if (decide())
        {
            state = 3;
            break;
        }

        state = 4;
    }

    return 0;
}

void loop_end_is_function_end(std::int32_t* first, std::int32_t* second, std::int32_t count)
{
    std::int32_t spare = 0;

    for (std::int32_t index = 0; index < count; ++index)
    {
        spare         = first[index];
        first[index]  = second[index];
        second[index] = spare;
    }
}

std::int32_t maybe_no_pass(std::int32_t limit)
{
    std::int32_t best = 0;

    for (std::int32_t index = 0; index < limit; ++index)
    {
        best = index;
    }

    return best;
}

std::int32_t condition_variables()
{
    if (const bool found = decide())
    {
        return found ? 1 : 0;
    }

    while (const bool more = decide())
    {
        consume(more ? 2 : 3);
    }

    return 0;
}

std::int32_t fall_into_update(std::int32_t key)
{
    std::int32_t result = 0;

    switch (key)
    {
        case 0:
            result = 1;
            [[fallthrough]];
        case 1:
            result += 2;
            break;
        default:
            break;
    }

    return result;
}

std::int32_t member_beside_read()
{
    Pair pair{};
    pair.a = 1;
    return pair.b;
}

std::int32_t member_then_copy()
{
    Pair pair{};
    pair.a = 1;
    const Pair copy = pair;
    return copy.b;
}

std::int32_t never_entered(std::int32_t kept)
{
    for (std::uint32_t index = 5U; index < 3U; ++index)
    {
        kept = 10;
        ++kept;
    }

    return kept;
}
} // namespace corpus
