/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_array_bound_local.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

/*
 * R372 non-compliant — MISRA C++:2023 Rule 8.7.1 with an index or an offset held in a
 * local. A local of integer type initialized with a constant, read and never written
 * or tested anywhere in its function, holds that constant wherever it is used, so
 * 'a[ idx ]' with idx = 12 on a ten-element array forms a pointer outside it as
 * plainly as 'a[ 12 ]' does: past the end, before the start, and by '+'.
 *
 * Only a constant written as one -- or a const object -- was read until 2026-10-17.
 * MISRA C Rule 18.1 asks the same through the twin.
 */
#include <cstdint>

namespace corpus
{
std::int32_t consume(std::int32_t value);

std::int32_t read_outside()
{
    std::int32_t       values[10] = {};             //@ R399
    std::int32_t       past       = 12;
    std::int32_t       before     = -1;
    std::int32_t       beyond     = 11;
    std::int32_t       passed     = 15;
    const std::int32_t total      = consume(passed);

    return values[past] + values[before] + *(values + beyond) + values[passed] + total; //@ R372 R372 R372 R372
}
} // namespace corpus
