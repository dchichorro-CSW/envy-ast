/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6: the shapes the detector passes over, each a reading
 * or a limit, pinned here unmarked beside one real
 * finding, so that reversing a reading or closing a limit moves a line to a marker
 * rather than deleting a compliant file. Unmarked here means passed over as built, never
 * compliant: several of these are non-compliant by the letter.
 *
 * Unmarked: a default argument judged by the ordinary clauses where it is written, where
 * the letter's call regime would ask for the parameter's own type (R352-D4); a range-based
 * for's variable widening the element it is initialized from, which is read as named
 * (R352-D6); what a new-expression initializes with, which is no variable (R352-D7); the
 * argument a placement new passes to a user's operator new (a limit); and the body of a
 * generic lambda, whose specializations the traversal does not reach (a limit every
 * per-node rule shares).
 */
#include <cstddef>
#include <cstdint>
#include <new>
#include <vector>

void* operator new(std::size_t size, void* where, std::int64_t tag); //@ R328

namespace corpus
{
    std::size_t counted(std::size_t limit = 0);

    std::int64_t readings(std::int32_t s32, const std::vector<std::int32_t>& values, void* buffer)
    {
        const std::int64_t first = s32 + 1; //@ R352
        std::int64_t       sum   = first;

        for (const std::int64_t value : values)
        {
            sum += value;
        }

        const std::int64_t* placed = new (buffer, 7) std::int64_t(s32 + 1); //@ R457

        const auto narrowed = [](auto given) { const std::uint8_t small = given + 1; return small; };

        return sum + *placed + static_cast<std::int64_t>(narrowed(s32)) +
               static_cast<std::int64_t>(counted());
    }
} // namespace corpus
