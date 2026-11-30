/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_literal_suffix_first.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 5.13.5 (R323).
********************************************************************************
*/

/*
 * R323 non-compliant — MISRA C++:2023 Rule 5.13.5: a lowercase l as the FIRST character
 * of a literal suffix, which is where it sits against the digits. The standard's own
 * examples, and the same in a controlling expression.
 */
#include <cstdint>

namespace corpus
{
    std::int64_t const  first_b = 0l;                   //@ R323
    std::uint64_t const first_d = 1lU;                  //@ R323
    std::int64_t const  first_h = 3ll;                  //@ R323
    long double const   first_j = 3.4l;                 //@ R323
} // namespace corpus

#if 2lu > 1                                             //@ R323
#endif
