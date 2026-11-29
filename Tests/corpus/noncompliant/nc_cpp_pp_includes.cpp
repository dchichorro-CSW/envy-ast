/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_includes.cpp
* Description: Non-compliant case for R437, R443 and R444.
********************************************************************************
*/

/*
 * R437 / R443 / R444 non-compliant — MISRA C++:2023 Rules 19.0.3, 19.2.2, 19.2.3.
 * The three ways an #include can be written wrongly: a header name containing a
 * comment-opening sequence, a name produced by macro expansion rather than
 * written out, and an include placed after a declaration rather than with the
 * others at the top of the file.
 */
#include "ppdir//pp_inner.h"                //@ R444

/* After macro replacement this leaves two string literals rather than one header name,
   and the implementation is left to glue them together. A macro leaving a proper
   "filename" behind is permitted and is not written here. */
#define INNER_DIR  "ppdir/"
#define INNER_LEAF "pp_inner.h"
#include INNER_DIR INNER_LEAF               //@ R443

namespace corpus
{
using Length = Inner;

#include "ppdir/pp_inner.h"                 //@ R437

Length doubled(Length value)
{
    return value + value;
}

} // namespace corpus