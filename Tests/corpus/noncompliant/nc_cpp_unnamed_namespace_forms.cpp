/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnamed_namespace_forms.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.3.1 (R397).
********************************************************************************
*/

/*
 * R397 non-compliant — the markers are in the companion header.
 */
#include "nc_cpp_unnamed_namespace_forms.hpp"

#include <cstdint>

namespace corpus_forms
{
    std::int32_t total()
    {
        return inline_helper() + doubly_hidden();
    }
}
