/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_include_macro_forms.cpp
* Description: Compliant case for MISRA C++:2023 Rule 19.2.2 (R443).
********************************************************************************
*/

/*
 * R443 compliant -- MISRA C++:2023 Rule 19.2.2: a header name that arrives through a
 * macro and is one of the two permitted forms once the macro is replaced. A macro
 * leaving '<' ... '>' behind is the angled form, however the tokens between are
 * combined; one leaving a single string literal is the quoted form, whether an
 * object-like macro holds it or a function-like one makes it. The first three were
 * reported until 2026-10-16 -- the review of the C rule found `#define STD_HDR
 * <cstddef>` among them -- when the shape of the expansion was judged by following a
 * chain of one-token macros and nothing else. A function-like macro is Rule 19.0.2's
 * whatever it expands to, and the stringizing operator Rule 19.3.1's.
 */
#define IM_ANGLED <cstddef>
#include IM_ANGLED

#define IM_ANGLED_OF(leaf) <leaf>                       //@ R436
#include IM_ANGLED_OF(cstdint)

#define IM_QUOTED(path) #path                           //@ R445
#include IM_QUOTED(ppdir/pp_inner.h)

#define IM_NOTHING
#include <climits> IM_NOTHING

namespace corpus
{
    Inner include_forms(Inner value);

    Inner include_forms(Inner value)
    {
        return value + value;
    }
} // namespace corpus
