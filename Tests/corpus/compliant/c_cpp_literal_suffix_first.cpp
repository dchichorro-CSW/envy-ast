/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_literal_suffix_first.cpp
* Description: Compliant case for MISRA C++:2023 Rule 5.13.5 (R323).
********************************************************************************
*/

/*
 * R323 compliant — MISRA C++:2023 Rule 5.13.5 forbids a lowercase l only as the first
 * character of a suffix; one later in the suffix is beside a letter, not the digits,
 * and the standard's own example gives 2Ull as compliant. A user-defined suffix, which
 * begins with an underscore, is outside the rule. Until 2026-10-16 the twin of C's
 * Rule 7.3 tested the whole spelling and reported all of these: seven on spdlog, every
 * one a 'ull'.
 *
 * In a directive the C++ twin of Rule 7.2 is not asked: Rule 5.13.4 applies to the
 * integer literals that exist after preprocessing.
 */
#include <cstdint>

namespace corpus
{
    std::uint64_t const later_c = 1Lu;
    std::uint64_t const later_e = 2uLL;
    std::uint64_t const later_f = 2Ull;
    std::uint64_t const later_g = 0ull;

    struct Litre
    {
        long double amount;
    };

    constexpr Litre operator""_l(long double value) noexcept
    {
        return Litre{ value };
    }

    Litre const volume = 42.1_l;
} // namespace corpus

#if 2ul > 1
#endif

#if 0xFFFFFFFFFFFFFFFF > 1
#endif
