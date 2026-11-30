/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_literals.cpp
* Description: Non-compliant C++ case: literals.
********************************************************************************
*/

/*
 * R321 / R322 / R323 / R324 non-compliant — MISRA C++:2023 Rules 5.13.3, 5.13.4,
 * 5.13.5 and 5.13.6. A constant written in octal because of a leading zero; an
 * unsigned constant with no unsigned suffix; a suffix beginning with a lowercase
 * l, which most typefaces render like the digit one; and a long long constant
 * carrying a single L, which says neither the width nor the signedness.
 */
#include <cstdint>
namespace corpus
{
std::int32_t leading_zero()
{
    return 052;                             //@ R321
}

std::uint32_t all_ones()
{
    return 0xFFFFFFFF;                      //@ R322
}

std::int32_t lowercase_suffix()
{
    return 42l;                             //@ R323
}

std::int64_t single_l()
{
    return 9223372036854775807L;            //@ R324
}

std::uint64_t single_l_unsigned()
{
    return 18446744073709551615UL;          //@ R324
}

} // namespace corpus