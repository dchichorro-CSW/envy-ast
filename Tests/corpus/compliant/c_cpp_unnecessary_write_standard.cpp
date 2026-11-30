/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_standard.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1, the shapes the guideline's own example
 * calls compliant, written afresh: a parameter written through a reference and then
 * returned; a loop counter observed by its own test; a value written on a loop's last
 * pass, which the loop clause takes as observed because the object is observed in the
 * loop; a value observed on one of two paths; a value passed and never read; members
 * written beside one that is read, since reading part of an object observes all of it;
 * an object whose destructor is not trivial; and a write through a reference parameter,
 * which is not an object.
 */
#include <cstdint>
#include <mutex>

namespace corpus
{
void consume(std::int32_t value);

std::int32_t through_a_reference(std::int32_t given)
{
    std::int32_t& alias = given;
    alias++;
    return given;
}

std::int32_t loop_clause(std::int32_t kept, std::int32_t bumped)
{
    for (std::int32_t step = 0; step < 8; ++step)
    {
        consume(kept);
        ++kept;
        ++bumped;
    }

    return bumped;
}

std::int32_t one_path_observes(bool choose, std::int32_t first)
{
    std::int32_t other = 4;

    if (choose)
    {
        return first;
    }

    return other;
}

struct Corner
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
    std::int32_t w;
};

std::int32_t part_observes_whole()
{
    Corner corner{};
    corner.x = 5;
    corner.z = 7;
    return corner.y;
}

void guarded(std::mutex& gate)
{
    const std::lock_guard<std::mutex> hold{ gate };
}

void bump_through(std::int32_t& counter)
{
    counter++;
}
} // namespace corpus
