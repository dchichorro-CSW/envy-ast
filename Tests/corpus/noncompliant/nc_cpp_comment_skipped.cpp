/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_comment_skipped.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 5.7.1 and 5.7.3 (R315, R317).
********************************************************************************
*/

/*
 * R315 R317 non-compliant -- MISRA C++:2023 Rules 5.7.1 and 5.7.3, in regions the
 * preprocessor is excluding. Comments are recognised before conditional inclusion
 * excludes anything, so a comment in excluded code is still a comment, and both rules
 * apply there as in live code; the C file nc_comment_skipped.c holds the same shapes.
 * Rule 5.7.1 is narrower than C's Rule 3.1 -- it constrains a C-style comment only --
 * so a // inside one is not its finding -- and it does not end the search for a
 * block-comment opener after it, which it did until 2026-10-16. Markers sit after a
 * comment has closed, or before a line comment's backslash.
 */
#include <cstdint>

#if 0
/* an excluded comment with a second /* opener */       //@ R315
#endif

#ifdef CS_NEVER_DEFINED
// an excluded line comment that swallows               //@ R317 \
   the line below
#endif

#if 1
#else
/* the branch not taken, opening /* again */            //@ R315
// and continuing onto the next line                    //@ R317 \
   which is part of it
#endif

#if 0
/* a // first, which is no finding in C++, and then /* */  //@ R315
#endif

#if 0
#elif defined(CS_NEVER_DEFINED)
/* an #elif not taken: /* */                            //@ R315
// spliced as well                                      //@ R317 \
   here
#endif

namespace corpus
{
    std::int32_t skipped();

    std::int32_t skipped()
    {
        return 0;
    }
} // namespace corpus
