/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.cpp
* Description: Source file of the whole-program case nc_cpp_enum_unused.
********************************************************************************
*/

/*
 * R306 (MISRA C++:2023 Rule 0.2.3) — an enumeration in an unnamed namespace that
 * nothing names and none of whose enumerators is used.
 *
 * The companion to c_cpp_enum_used_by_enumerator. Counting enumerator uses must not
 * switch the rule off: an enumeration nothing reaches at all is still one a reviewer
 * cannot tell from a leftover, which is what the rule exists to say.
 */
#include "a.hpp"

namespace
{
    // Nothing names the type, and nothing uses either enumerator.
    enum GenuinelyUnused                //@ R395 R306
    {
        GU_First,
        GU_Second
    };

    // Nor this one: an enumerator of a *different* enumeration being used is no help.
    enum AlsoUnused                     //@ R395 R306
    {
        AU_Only
    };

    enum Reached                        //@ R395
    {
        REACHED_Value
    };
}

namespace corpus
{
    std::int32_t only_one_is_reached()
    {
        return static_cast<std::int32_t>(REACHED_Value);
    }
}
