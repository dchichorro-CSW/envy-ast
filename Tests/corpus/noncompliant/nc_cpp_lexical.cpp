/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lexical.cpp
* Description: Non-compliant C++ case: lexical.
********************************************************************************
*/

/*
 * R314 / R315 / R317 / R320 non-compliant — MISRA C++:2023 Rules 5.0.1, 5.7.1,
 * 5.7.3 and 5.13.2. A trigraph-like sequence, which C++17 no longer replaces so
 * that what it means now depends on which edition the reader has in mind; a
 * block-comment opener inside a C-style comment, where it does nothing and so
 * marks a comment that does not span what its author thought; a line-splicing
 * backslash ending a single-line comment, which swallows the line after it; and
 * an escape sequence that runs into the character following it.
 */
#include <cstdint>

/* an opener inside a C-style comment: /* the comment ends here anyway */   //@ R315

namespace corpus
{
const char* date_hint()
{
    return "(Date should be in the form ??-??-??)";  //@ R314 R314 R314
}

const char* unterminated_escape()
{
    return "\x41g";                         //@ R320
}

std::int32_t spliced()
{
    std::int32_t value = 1;

    value = 2;      // this comment swallows the next line     //@ R317 R302 \
    value = 3;

    return value;
}

} // namespace corpus