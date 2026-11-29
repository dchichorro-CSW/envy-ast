/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnamed_namespace_macro.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.3.1 (R397).
********************************************************************************
*/

/*
 * R397 non-compliant — the marker is in the companion header, on the line where the
 * macro is expanded.
 */
#include "nc_cpp_unnamed_namespace_macro.hpp"

#include <cstdint>

namespace corpus_macro
{
    std::int32_t total()
    {
        return from_macro();
    }
}
