/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lit_pasted.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 5.13.3 and 5.13.5 (R321, R323).
********************************************************************************
*/

/*
 * R321 R323 non-compliant -- constants the token-pasting operator forms, in C++. A
 * pasted literal is written nowhere -- its spelling lives in the preprocessor's
 * scratch buffer -- so it is reported where the macro that formed it is invoked, the
 * line that has to change. The C file nc_lit_pasted.c holds the same shapes. The
 * pasting operator is Rule 19.3.1's wherever it is used.
 */
#include <cstdint>

#define LP_JOIN(a, b) a ## b                            //@ R445
#define LP_LONG(x) x ## L                               //@ R445

namespace corpus
{
    std::int64_t pasted();

    std::int64_t pasted()
    {
        std::int64_t const octal = LP_JOIN(0, 17);      //@ R321
        std::int64_t const wide = LP_LONG(012);         //@ R321
        std::int64_t const nine = LP_JOIN(0, 11);       //@ R321
        std::int64_t const lower = LP_JOIN(5, l);       //@ R323
        std::int64_t const pair = LP_JOIN(6, ll);       //@ R323
        std::uint64_t const first = LP_JOIN(7, lu);     //@ R323
        std::int64_t const upper = LP_LONG(8);

        return octal + wide + nine + lower + pair + static_cast<std::int64_t>(first) +
               upper;
    }
} // namespace corpus
