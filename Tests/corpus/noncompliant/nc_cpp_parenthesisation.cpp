/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_parenthesisation.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.0.1 (R356).
********************************************************************************
*/

/*
 * R356 non-compliant — MISRA C++:2023 Rule 8.0.1. Parentheses should make an
 * expression's meaning appropriately explicit.
 *
 * C++ has a great many operators and their relative precedences are not intuitive.
 * The classic trap is that the bitwise operators bind more loosely than the
 * comparisons, so 'flags & MASK == 0' tests something quite different from what it
 * appears to.
 *
 * The rule uses a ranking table of its own, and asks that each operand of an
 * expression be parenthesized, rank 14, or rank no higher than the expression. The
 * cases below are the standard's own worked examples.
 */
#include <cstdint>

namespace corpus
{
std::int32_t mixed(std::int32_t a, std::int32_t b, std::int32_t c)
{
    std::int32_t result = 0;

    // '<<' ranks 11; its right operand '+' ranks 12 and so binds more tightly than
    // the shift, which nothing here says.
    result += a << b + c;                   //@ R356 R350 R350

    // '&' ranks 8; '==' ranks 9. This tests 'a & (b == c)', not '(a & b) == c'.
    result += a & b == c;                   //@ R356 R350 R347

    // The conditional operator ranks 3, so its condition needs parentheses as a
    // whole — '||' ranks 4, which is higher.
    result += (a && b) || c ? 1 : 0;        //@ R356 R348 R348 R348

    return result;
}

std::int32_t conditional_operands(std::int32_t a, std::int32_t b)
{
    // The conditional operator ranks 3, so both the comparison (9) and the
    // subtraction (12) need parentheses; 'a' alone ranks 14 and does not.
    return a == b ? a : a - b;              //@ R356 R356
}

std::int32_t logical_mixture(bool a, bool b, bool c)
{
    return (a && b || c) ? 1 : 0;           //@ R356
}

std::int32_t sizeof_operand(std::int32_t x, std::int32_t y)
{
    // Measures x and then adds y, which is not what it looks like.
    return static_cast<std::int32_t>(sizeof x) + y;     //@ R356
}
} // namespace corpus
