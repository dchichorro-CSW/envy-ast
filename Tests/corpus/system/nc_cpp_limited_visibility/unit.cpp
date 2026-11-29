/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_limited_visibility.
********************************************************************************
*/

/* R304 (0.2.1) / R306 (0.2.3): an entity with limited visibility that nothing in
   the translation unit ever names.

   These are the first MISRA C++ rules on the whole-program engine, and they had
   to be system cases: an ordinary corpus fixture never runs that phase.

   Limited visibility is what makes them answerable at all — a variable with
   internal or no linkage, and a type declared in block scope or an unnamed
   namespace, cannot be named from anywhere else, so one unit settles it. That is
   why the standard classes both Single Translation Unit despite the machinery.

   Note where they stop. MISRA C's Rules 2.3 and 2.8 ask about the whole *project*,
   so an unused external definition is theirs; these two do not reach that far, and
   the last two declarations show the boundary. */
#include <cstdint>

namespace corpus
{
namespace
{
using UnusedAlias = std::int32_t;                   //@ R306

struct UnusedTag                                    //@ R306
{
    std::int32_t value;
};

std::int32_t unused_internal = 0;                   //@ R304 R340

using UsedAlias = std::int32_t;

std::int32_t used_internal = 0;                     //@ R340
} // namespace

std::int32_t work() //@ R337
{
    // Block scope is limited visibility too.
    using LocalUnused = std::int32_t;               //@ R306

    struct LocalTag                                 //@ R306
    {
        std::int32_t value;
    };

    std::int32_t unused_local = 0;                  //@ R304

    const UsedAlias held = 1;

    return held + used_internal;
}

// External linkage, so another unit could name it: outside both rules, whatever
// this unit does with it. R304 must stay silent.
std::int32_t externally_visible = 0;                //@ R340 R337

// A parameter is excluded from Rule 0.2.1 by name — an unused one is Rule 0.2.2's
// business. R304 must stay silent here too.
std::int32_t ignores_its_argument(std::int32_t given)   //@ R305 R337
{
    return 0;
}
} // namespace corpus
