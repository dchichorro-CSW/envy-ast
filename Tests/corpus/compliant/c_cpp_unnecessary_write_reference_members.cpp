/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_reference_members.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and references held by a local. A write
 * through a reference member lands in the object the reference names, which outlives the
 * holder: a context passed by value carrying a counter of the caller's, a pair of
 * references, a view written in a loop. Such a holder is not tracked at all.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void notify();

struct Counters
{
    std::int32_t& hits;
};

void bump(std::int32_t& hits)
{
    Counters counters{ hits };
    counters.hits += 1;
}

void set_twice(std::int32_t& hits)
{
    Counters counters{ hits };
    counters.hits = 1;
    notify();
    counters.hits = 2;
}

struct ParseContext
{
    const char*   text;
    std::int32_t& errors;
};

void parse_one(ParseContext context)
{
    if (*context.text == '\0')
    {
        context.errors += 1;
    }
}

void split(std::int32_t& low, std::int32_t& high)
{
    std::pair<std::int32_t&, std::int32_t&> out{ low, high };
    out.first  = produce(1);
    out.second = produce(2);
}

struct OutView
{
    std::int32_t& total;
};

void sum(const std::int32_t* values, std::int32_t count, std::int32_t& total)
{
    OutView view{ total };
    view.total = 0;

    for (std::int32_t index = 0; index < count; ++index)
    {
        view.total += values[index];
    }
}
} // namespace corpus
