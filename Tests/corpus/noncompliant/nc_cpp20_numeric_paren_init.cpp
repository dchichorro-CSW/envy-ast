/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp20_numeric_paren_init.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

//@std c++20
/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over C++20's parenthesised aggregate initialization,
 * which initializes a variable exactly as the braced form does (the fidelity review's
 * amendment 8): the standard's own aggregate, written with parentheses, reports its
 * middle element and nothing else; and an array the same way.
 */
#include <cstdint>

namespace corpus
{
    struct Triple
    {
        std::int32_t x;
        std::int64_t y;
        std::int64_t z;
    };

    std::int64_t parenthesised(std::int16_t s16, std::int32_t s32)
    {
        const Triple       triple(s16 + s16, s16 + s16, s16); //@ R352
        const std::int64_t values[2](s32 + s32, s32);        //@ R352 R399

        return triple.y + values[0];
    }
} // namespace corpus
