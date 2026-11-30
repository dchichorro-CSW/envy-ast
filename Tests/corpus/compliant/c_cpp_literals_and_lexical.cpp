/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_literals_and_lexical.cpp
* Description: Compliant C++ case: literals and lexical.
********************************************************************************
*/

/*
 * Compliant for chapter 5's twin set: every constant states its base plainly and
 * its suffix in full, escapes end where the literal or the next escape begins,
 * and no comment hides an opener or a line splice.
 *
 * The false-positive guards matter as much as the cases: a hexadecimal constant
 * begins with a zero without being octal, the single digit zero is an octal
 * constant the rule permits, an uppercase L is the correct suffix rather than a
 * violation of the lowercase-l rule, and a URI's :// inside a comment is not a
 * comment opener — see https://example.invalid/path for the shape that has
 * caught this before.
 */
#include <cstdint>
namespace corpus
{
std::int32_t hexadecimal()
{
    return 0x2A;
}

std::int32_t plain_zero()
{
    return 0;
}

std::uint32_t all_ones()
{
    return 0xFFFFFFFFU;
}

std::int32_t uppercase_suffix()
{
    return 42L;
}

std::int64_t doubled_l()
{
    return 9223372036854775807LL;
}

std::uint64_t doubled_l_unsigned()
{
    return 18446744073709551615ULL;
}

const char* terminated_escape()
{
    return "\x41" "g";
}

const char* no_trigraph()
{
    return "Is that so? Yes.";
}

} // namespace corpus