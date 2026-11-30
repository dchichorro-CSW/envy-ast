/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_local_entities.
********************************************************************************
*/

/* The unit that includes both headers, which is what makes the pair meet.
 *
 * ONE translation unit, deliberately. Across two units the two local classes
 * never merged, because an entity with internal or no linkage carries its unit
 * in its key -- so a two-unit fixture would pass before the fix as well as
 * after, and a fixture that cannot fail is the shape CLAUDE.md warns about: it
 * looks exactly like a passing compliant one.
 */
#include "alpha.hpp"
#include "beta.hpp"

#include <cstdint>

namespace corpus
{
    std::int32_t use_locals(std::int32_t given) //@ R337
    {
        return alpha(given) + beta(given);
    }
} // namespace corpus
