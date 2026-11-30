/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lit_in_condition.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 5.13.3 and 5.13.5 (R321, R323).
********************************************************************************
*/

/*
 * R321 R323 non-compliant -- MISRA C++:2023 Rules 5.13.3 and 5.13.5, the C++ twins
 * of chapter 7's octal and lowercase-l rules, in the controlling expression of #if
 * and #elif: written in the directive, and brought in by a macro only a directive
 * expands, which is reported where the constant is written. No syntax tree holds any
 * of them. A lowercase l is C++'s only as the first character of the suffix.
 */
#include <cstdint>

#define LC_MODE 010                                     //@ R321
#define LC_VERSION 5l                                   //@ R323

#if LC_MODE == 8
#endif

#if LC_VERSION > 3L
#endif

#if 010 == 8                                            //@ R321
#endif

#if 3lU > 1                                             //@ R323
#endif

#if 0
#elif 017 > 1                                           //@ R321
#endif

#if 0
#elif 4lu > 1                                           //@ R323
#endif

namespace corpus
{
    std::int32_t in_condition();

    std::int32_t in_condition()
    {
        return 0;
    }
} // namespace corpus
