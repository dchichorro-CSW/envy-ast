/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_header_scope.cpp
* Description: Compliant C++ case: preprocessor header scope.
********************************************************************************
*/

/*
 * R314 R315 R317 R435 R437 R441 R445 R446 R449 compliant — the C++ twins, in a
 * project header that writes their compliant forms. Its linkage specifications are
 * the case MISRA C++ Rule 19.0.3 names: the tokens that open and close one are not
 * code, so an #include inside or after one is still with the others at the top.
 * Until 2026-10-16 that was reported, here in the main file as in the header, which the
 * layer did not read then.
 */
extern "C" {
#include <stddef.h>
}

#include "c_cpp_pp_header_scope.hpp"

namespace corpus
{
    std::int32_t scope_answer();

    std::int32_t scope_answer()
    {
        return scope_doubled(2);
    }
} // namespace corpus
