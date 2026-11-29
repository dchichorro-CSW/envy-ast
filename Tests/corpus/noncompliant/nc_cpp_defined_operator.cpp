/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_defined_operator.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 19.1.1 (R439).
********************************************************************************
*/

/*
 * R439 non-compliant — MISRA C++:2023 Rule 19.1.1. The 'defined' operator must
 * be written in one of the two forms the language gives it, and must not be
 * produced by expanding a macro inside a conditional-inclusion directive.
 *
 * Only the expansion half can be tested here. A malformed *form* — 'defined'
 * with nothing after it, or an unclosed parenthesis — is rejected by the
 * compiler outright, so no such unit ever reaches an analyser; the detector
 * checks it anyway, but a fixture for it cannot be written.
 *
 * The expansion half is the one that ships. The compiler warns and carries on,
 * and an implementation is not required to treat a 'defined' token that arrives
 * through expansion as the operator at all.
 */
#include <cstdint>

namespace corpus
{
#define FEATURE_A 1
#define FEATURE_B 0

#define IS_DEFINED defined
#define VIA_ANOTHER IS_DEFINED

#if IS_DEFINED(FEATURE_A)                   //@ R439
const std::int32_t direct_expansion = 1;
#endif

#if VIA_ANOTHER(FEATURE_A)                  //@ R439
const std::int32_t nested_expansion = 1;
#endif

#if defined(FEATURE_B)
const std::int32_t unrelated = 0;
#elif IS_DEFINED(FEATURE_A)                 //@ R439
const std::int32_t on_the_elif = 1;
#endif
} // namespace corpus
