/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_comment_skipped.cpp
* Description: Compliant case for MISRA C++:2023 Rules 5.7.1 and 5.7.3 (R315, R317).
********************************************************************************
*/

/*
 * R315 R317 compliant -- comments in excluded regions that open nothing and continue
 * nothing. A // inside a C-style comment is not Rule 5.7.1's, which constrains only
 * the block-comment opener; a URI is plain text; and a backslash that is not the last
 * character of the line splices nothing.
 */
#include <cstdint>

#if 0
/* a plain excluded comment, holding // two slashes */
#endif

#ifdef CS_NEVER_DEFINED
// a URI: https://example.org/rule//5.7.1
#endif

#if 1
#else
// a backslash \ in the middle of the line
#endif

namespace corpus
{
    std::int32_t skipped();

    std::int32_t skipped()
    {
        return 0;
    }
} // namespace corpus
