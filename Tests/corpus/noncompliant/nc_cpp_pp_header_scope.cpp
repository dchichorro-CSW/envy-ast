/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_header_scope.cpp
* Description: Non-compliant C++ case: preprocessor header scope.
********************************************************************************
*/

/*
 * R314 R315 R317 R435 R437 R441 R445 R446 R449 non-compliant — the MISRA C++:2023
 * twins of the preprocessor and comment rules, every finding in the companion header
 * nc_cpp_pp_header_scope.hpp, which until 2026-10-16 the layer did not read. See
 * nc_pp_header_scope.c for the C side.
 */
#include "nc_cpp_pp_header_scope.hpp"

namespace corpus
{
    std::int32_t scope_answer();

    std::int32_t scope_answer()
    {
        return scope_pick(1);
    }
} // namespace corpus
