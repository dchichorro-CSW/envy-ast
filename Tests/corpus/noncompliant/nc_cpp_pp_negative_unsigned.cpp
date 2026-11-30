/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_negative_unsigned.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5 in conditional inclusion, where every operand has the
 * type intmax_t or uintmax_t. Nothing is promoted there, nothing is floating, and every
 * operand is a constant the first exception excuses unless it is negative -- so the one
 * conversion the rule reports is a negative value the usual arithmetic conversions make
 * unsigned, at the operator, on the side the value is. The preprocessor's evaluator
 * reports exactly that point, and the analyser reads it (rules_diagnostics.cpp).
 *
 * The conditions that convert nothing negative stay silent: a non-negative operand
 * against an unsigned one, and a shift, which performs no usual arithmetic conversions.
 */
#define CORPUS_NEGATIVE (-1)
#define CORPUS_VERSION 5

#if CORPUS_NEGATIVE < 0U //@ R351
#define CORPUS_FIRST 1
#endif

#if (CORPUS_VERSION - 10) > 0U //@ R351
#define CORPUS_SECOND 1
#endif

#if (0U + CORPUS_NEGATIVE) == 0 //@ R351
#define CORPUS_THIRD 1
#endif

#if CORPUS_VERSION > 0U
#define CORPUS_FOURTH 1
#endif

#if (CORPUS_NEGATIVE << 2U) != 0
#define CORPUS_FIFTH 1
#endif

#include <cstdint>

namespace corpus
{
    extern const std::int32_t value;
} // namespace corpus
