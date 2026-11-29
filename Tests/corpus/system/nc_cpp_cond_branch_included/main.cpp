/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: Source file of the whole-program case nc_cpp_cond_branch_included.
********************************************************************************
*/

/*
 * R440 non-compliant — MISRA C++:2023 Rule 19.1.2, which names #else and #elif in its
 * own title: a branch written in a header included between an #if and its #endif in
 * this file. See the C group nc_cond_branch_included for the reasoning. The headers are
 * not guarded, so Rule 19.2.1 is reported where each is included.
 */
#include <cstdint>

#define CB_ON 1

#if CB_ON
#include "else_part.hpp"                                //@ R442
#endif

#if CB_ON
#include "elif_part.hpp"                                //@ R442
#endif

#ifdef CB_ON
#include "else_again.hpp"                               //@ R442
#endif

int main()                                              //@ R429
{
    return CB_ON;
}
