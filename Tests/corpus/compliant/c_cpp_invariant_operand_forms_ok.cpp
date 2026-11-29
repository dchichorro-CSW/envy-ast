/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_invariant_operand_forms_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

/*
 * R301 compliant — MISRA C++:2023 Rule 0.0.2. Each comparison below can come out
 * either way:
 *
 *   - a floating object compared with itself is false when it holds a NaN, which is
 *     what 'd != d' is written to ask;
 *   - a volatile object is read twice, and the two reads may differ;
 *   - two different objects, or two different members of one, are not one object;
 *   - comparisons of one object whose intervals overlap without covering its range;
 *   - a Boolean compared with a value it can hold.
 */
#include <cstdint>

namespace corpus
{
struct Range
{
    std::int32_t low;
    std::int32_t high;
};

std::int32_t decide(float d, volatile std::int32_t reading, std::int32_t a, std::int32_t b, //@ R393
                    Range const& range, bool flag, std::int8_t s8a)
{
    std::int32_t result = 0;

    if (d != d)
    {
        result = 1;
    }

    if (reading == reading)                     //@ R313
    {
        result = 2;
    }

    if ((a == b) && (range.low < range.high))
    {
        result = 3;
    }

    if ((s8a > 10) && (s8a < 20))
    {
        result = 4;
    }

    if (flag == true)
    {
        result = 5;
    }

    return result;
}
} // namespace corpus
