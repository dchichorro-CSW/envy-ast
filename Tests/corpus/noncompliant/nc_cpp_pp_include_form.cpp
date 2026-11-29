/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_include_form.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 19.2.2 (R443).
********************************************************************************
*/

/*
 * R443 non-compliant -- MISRA C++:2023 Rule 19.2.2, which, like MISRA C Rule 20.3,
 * applies after macro replacement: what follows the directive is not one header name
 * and nothing more. A macro leaving bare tokens, which the compiler refuses outright;
 * a stray token after a name; and a macro adding one after it. The C file
 * nc_pp_include_form.c holds the same shapes; nc_cpp_pp_includes.cpp holds the two
 * string literals a macro leaves for the implementation to glue.
 *
 * The pragma is NOT this rule's finding although the compiler refuses its file name
 * with the same diagnostic: it is not an include directive. It is Rule 19.6.1's.
 */
#include <cstdint>

#define IF_BARE ppdir/pp_inner.h
#include IF_BARE                                        //@ R443

#include <cstddef> extra                                //@ R443

#define IF_TRAILING if_tail
#include "ppdir/pp_inner.h" IF_TRAILING                 //@ R443

#pragma GCC dependency ppdir/pp_inner.h                 //@ R450

namespace corpus
{
    std::int32_t include_form();

    std::int32_t include_form()
    {
        return 0;
    }
} // namespace corpus
