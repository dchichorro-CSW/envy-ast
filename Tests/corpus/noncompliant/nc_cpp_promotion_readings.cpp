/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_promotion_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5: the shapes the detector passes over, each a reading
 * or a limit, pinned here unmarked beside one real
 * finding, so that reversing a reading or closing a limit moves a line to a marker
 * rather than deleting a compliant file. Unmarked here means passed over as built, never
 * compliant: every one of these is non-compliant by the letter.
 *
 * Unmarked: a constant narrower than int that a system header's macro spells whole --
 * <cstdint>'s UINT8_MAX carries the ui8 suffix on this target, so it has the type the
 * macro names and is promoted where the language gives it int (R351-D2); the body of a
 * generic lambda, whose specializations the traversal does not reach (a limit every
 * per-node rule shares); an operand of a conditional inclusion that '&&' leaves
 * unevaluated, and the arms of a conditional operator there, which the preprocessor
 * converts without the warning the detector reads (R351-D3).
 */
#include <cstdint>

#define CORPUS_NEGATIVE (-1)

#if 0 && (CORPUS_NEGATIVE < 0U)
#define CORPUS_DEAD 1
#endif

#if (1 ? CORPUS_NEGATIVE : 0U) != 0
#define CORPUS_ARM 1
#endif

namespace corpus
{
    std::int32_t readings(std::int32_t s32, std::uint8_t u8a, std::uint8_t u8b)
    {
        std::int32_t total = u8a + u8b; //@ R351 R351

        if (s32 > UINT8_MAX)
        {
            total += 1;
        }

        const auto next = [](auto value) { return value + 1; };
        total += next(u8a);

        return total;
    }
} // namespace corpus
