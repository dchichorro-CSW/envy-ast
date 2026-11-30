/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: Source file of the whole-program case nc_cpp_cond_branch_context.
********************************************************************************
*/

/*
 * R440 non-compliant once -- MISRA C++:2023 Rule 19.1.2 -- and the two orphaned
 * branches it must NOT report: a stray #else with no #if anywhere, and an #elif read
 * after the conditional before it has closed. The one finding is the #if left open
 * at the end of this file, whose #else and #endif are in tail.hpp. See the C group
 * nc_cond_branch_context for the reasoning. The headers cannot be guarded, so Rule
 * 19.2.1 is reported where each is included, and the last #include follows code,
 * which is Rule 19.0.3's.
 */
#include <cstdint>

#define CX_ON 1

#include "stray.hpp"                                    //@ R442

#if CX_ON
#endif
#include "after.hpp"                                    //@ R442

int main()                                              //@ R429
{
    return CX_ON;
}

#if CX_ON                                               //@ R440
#include "tail.hpp"                                     //@ R442 R437
