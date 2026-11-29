/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnamed_namespace_source.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.3.1 (R397).
********************************************************************************
*/

/*
 * R397 compliant — MISRA C++:2023 Rule 10.3.1. The unnamed namespace is written in
 * the implementation file, which is where it belongs and what Rule 6.5.1 recommends:
 * a translation unit's own unnamed namespace is its own by definition, so nothing is
 * duplicated and nothing is reported.
 *
 * This is the shape the rule exists to push code towards, so it is the compliant
 * case that matters most.
 */
#include "c_cpp_unnamed_namespace_source.hpp"

#include <cstdint>

namespace
{
    std::int32_t helper()
    {
        return 6;
    }
}

namespace corpus_source
{
    std::int32_t published()
    {
        return helper();
    }
}
