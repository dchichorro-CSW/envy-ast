/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_invariant_operand_forms.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

/*
 * R301 non-compliant — MISRA C++:2023 Rule 0.0.2 over the three shapes folding cannot
 * reach, now asked of every controlling expression the C++ rule names:
 *
 *   - comparisons of one object with constants that settle the answer between them,
 *     as the left operand of '||' -- the standard's own example -- and of '&&';
 *   - a comparison the type of its operand settles: an unsigned value is never below
 *     zero, and a Boolean holds 0 or 1 once promoted, so '( a > b) == 2' and
 *     'flag < 2' have one answer (and Rule 7.0.1 reports the promotion as well);
 *   - an object compared with itself, in a statement's condition, the first operand
 *     of '?:' and the left operand of '&&' -- an integer, a pointer, an enumeration
 *     and a Boolean alike.
 *
 * The left operand of '&&' and '||' was asked only for a value the compiler folds,
 * and the last two shapes nowhere, until 2026-10-17. Clang's own graph finds the
 * body of the first Boolean comparison unreachable too, which is Rule 0.0.1.
 */
#include <cstdint>

namespace corpus
{
enum class Mode : std::uint8_t
{
    idle,
    busy
};

std::int32_t decide(std::int8_t s8a, std::int8_t s8b, std::uint16_t u16a, bool flag,
                    std::int32_t a, std::int32_t b, std::int32_t const* p, Mode m)
{
    std::int32_t result = 0;

    if (((s8a < 10) && (s8a > 20)) || (s8b == 5)) //@ R301
    {
        result = 1;
    }

    if ((u16a < 0U) && (s8b == 5))              //@ R301
    {
        result = 2;
    }

    if ((a > b) == 2)                           //@ R301 R347
    {
        result = 3;                             //@ R300
    }

    if (flag < 2)                               //@ R301 R347
    {
        result = 4;
    }

    if (a == a)                                 //@ R301
    {
        result = 5;
    }

    if (p != p)                                 //@ R301
    {
        result = 6;
    }

    if ((b <= b) && (a > 0))                    //@ R301
    {
        result = 7;
    }

    if (m != m)                                 //@ R301
    {
        result = 9;
    }

    if ((flag == flag) && (a > 0))              //@ R301
    {
        result = 10;
    }

    // Settled as a whole, so reported once, where it controls the statement, and
    // not again at the left operand of the outer '&&', which is part of it.
    if (((s8a < 0) && (s8a > 9)) && (s8a != 4)) //@ R301
    {
        result = 8;
    }

    return (a < a) ? result : 0;                //@ R301
}
} // namespace corpus
