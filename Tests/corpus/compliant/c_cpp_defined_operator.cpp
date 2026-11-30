/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_defined_operator.cpp
* Description: Compliant case for MISRA C++:2023 Rule 19.1.1 (R439).
********************************************************************************
*/

/*
 * R439 compliant — MISRA C++:2023 Rule 19.1.1. Both permitted forms of the
 * 'defined' operator, written in the directive itself where the preprocessor is
 * required to recognise them.
 *
 * The last case is the one that separates this rule from a name check: a macro
 * named in a condition is perfectly ordinary, and only a macro whose expansion
 * would *produce* the operator is a breach.
 */
#include <cstdint>

namespace corpus
{
#define FEATURE_A 1
#define LIMIT 4

#if defined(FEATURE_A)
const std::int32_t parenthesised = 1;
#endif

#if defined FEATURE_A
const std::int32_t bare_identifier = 1;
#endif

#if defined(FEATURE_A) && (LIMIT > 2)
const std::int32_t combined = 1;
#endif

#if !defined(FEATURE_B)
const std::int32_t negated = 1;
#endif

#if defined(FEATURE_A)
const std::int32_t on_the_if = 1;
#elif defined(FEATURE_B)
const std::int32_t on_the_elif = 0;
#endif
} // namespace corpus
