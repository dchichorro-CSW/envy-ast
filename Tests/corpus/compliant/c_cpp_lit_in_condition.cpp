/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lit_in_condition.cpp
* Description: Compliant case for MISRA C++:2023 Rules 5.13.3 and 5.13.5 (R321, R323).
********************************************************************************
*/

/*
 * R321 R323 compliant -- the constants of controlling expressions written as MISRA
 * C++ Rules 5.13.3 and 5.13.5 ask: no octal, and no lowercase l to begin a suffix --
 * `5Ul` begins with an uppercase U, which the rule's own example calls compliant --
 * and two the rules do not reach because the directive is never evaluated: an #elif
 * after a branch already taken, and a directive inside excluded code.
 */
#include <cstdint>

#define LC_LIMIT 5L

#if LC_LIMIT > 3L
#endif

#if 5Ul > 1U
#endif

#if 0x10 > 8
#endif

#if 1
#elif 010 > 4l
#endif

#if 0
#if 010 > 4l
#endif
#endif

namespace corpus
{
    std::int32_t in_condition();

    std::int32_t in_condition()
    {
        return 0;
    }
} // namespace corpus
