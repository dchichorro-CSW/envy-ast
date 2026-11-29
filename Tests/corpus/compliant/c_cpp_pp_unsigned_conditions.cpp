/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_unsigned_conditions.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 (C++ 7.0.5) compliant: conditional inclusions whose usual arithmetic conversions
 * make no negative value unsigned -- operands of one signedness, a non-negative operand
 * against an unsigned one (the first exception, every operand there being a constant),
 * and a shift, which performs no usual arithmetic conversions.
 */
#include <cstdint>

#define CORPUS_NEGATIVE (-1)
#define CORPUS_VERSION 5

#if CORPUS_NEGATIVE < 0
#define CORPUS_FIRST 1
#endif

#if CORPUS_VERSION > 0U
#define CORPUS_SECOND 1
#endif

#if (CORPUS_NEGATIVE << 2U) != 0
#define CORPUS_THIRD 1
#endif

#if (5U - 3U) == 2U
#define CORPUS_FOURTH 1
#endif

namespace corpus
{
    extern const std::int32_t value;
} // namespace corpus
