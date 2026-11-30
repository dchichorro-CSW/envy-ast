/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unwritten_member.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 - MISRA C++:2023 Rule 11.6.2: the same member-level clause, which the C++
 * amplification states as the C one does. A member never written, beside one that is.
 */
#include <cstdint>

namespace corpus
{
struct Pair
{
    std::int32_t first;
    std::int32_t second;
};

std::int32_t other_member()
{
    Pair held;                                      //@ R420

    held.first = 1;

    return held.second;                             //@ R402
}
} // namespace corpus
