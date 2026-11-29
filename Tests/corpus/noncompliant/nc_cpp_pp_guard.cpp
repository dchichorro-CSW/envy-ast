/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_guard.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 19.2.1 (R442).
********************************************************************************
*/

/*
 * R442 non-compliant — MISRA C++:2023 Rule 19.2.1. Two headers guard themselves
 * with the same identifier, so the second is skipped in its entirety and its
 * declarations go missing with nothing to report it. Only the first header's type
 * is usable here, which is the point.
 */
#include "ppdir/pp_dup_first.h"
#include "ppdir/pp_dup_second.h"            //@ R442

namespace corpus
{
FirstType doubled(FirstType value)
{
    return value + value;
}

} // namespace corpus