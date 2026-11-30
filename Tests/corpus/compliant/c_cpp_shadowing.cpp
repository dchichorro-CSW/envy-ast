/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_shadowing.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.1 (R334).
********************************************************************************
*/

/*
 * R334 compliant — MISRA C++:2023 Rule 6.4.1.
 *
 * Distinct names throughout, plus the rule's one exception: a constructor
 * parameter may take a member's name, provided the only use made of it is to
 * initialize that member. The idiom is everywhere and poses no risk, because the
 * two names never both matter at once.
 *
 * The last two functions are the ones a detector has to get right rather than the
 * obvious ones. Two sibling blocks are not nested, so a name used in each hides
 * nothing; and a name reused after an earlier block has closed is likewise in a
 * scope that no longer overlaps.
 */
#include <cstdint>

namespace corpus
{
class Holder
{
public:
    // The rule's exception, and the reason it exists: writing 'held( held )' is
    // clearer than inventing a second name for the same quantity.
    explicit Holder(std::int32_t held) : held(held)
    {
    }

    std::int32_t compute() const
    {
        const std::int32_t scaled = held * 2;

        return scaled;
    }

private:
    std::int32_t held;
};

std::int32_t distinct_names(std::int32_t given)
{
    std::int32_t total = 0;

    for (std::int32_t index = 0; index < given; ++index)
    {
        total += index;
    }

    return total;
}

std::int32_t sibling_blocks(std::int32_t given)
{
    std::int32_t total = 0;

    {
        const std::int32_t local = given;

        total += local;
    }

    {
        // A sibling block, not a nested one — the earlier scope has closed, so
        // this name hides nothing.
        const std::int32_t local = given * 2;

        total += local;
    }

    return total;
}
} // namespace corpus
