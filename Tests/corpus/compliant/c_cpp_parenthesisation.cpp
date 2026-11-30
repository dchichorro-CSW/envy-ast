/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_parenthesisation.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.0.1 (R356).
********************************************************************************
*/

/*
 * R356 compliant — MISRA C++:2023 Rule 8.0.1.
 *
 * The rule is a compromise rather than a demand for parentheses everywhere, and
 * these are the cases where it asks for none:
 *
 *   - an expression whose own ranking is 0, 1, 2 or 14 — the ends of the scale,
 *     where nothing can bind more loosely. That is why an assignment needs no
 *     parentheses around its right operand, however complicated it is;
 *   - operands that all tie with the expression, which leaves 'a + b - c + d'
 *     alone;
 *   - operands of ranking 14, which is every primary, postfix and unary
 *     expression — so 'a[ i ]->n' and '*p++' need nothing; and
 *   - a call argument, which is not an operand of a ranked operator at all.
 */
#include <cstdint>

namespace corpus
{
struct Cell
{
    std::int32_t value;
};

std::int32_t take(std::int32_t first, std::int32_t second);

std::int32_t explicit_grouping(std::int32_t a, std::int32_t b, std::int32_t c,
                               std::int32_t d)
{
    std::int32_t result = 0;

    // Unsigned operands, because Rule 7.0.4 wants a bit operation to stay clear of
    // the sign bit; the parenthesisation this fixture is about is unchanged by it.
    const std::uint32_t ua = static_cast<std::uint32_t>(a);
    const std::uint32_t ub = static_cast<std::uint32_t>(b);
    const std::uint32_t uc = static_cast<std::uint32_t>(c);

    result += static_cast<std::int32_t>(ua << (ub + uc));
    result += ((ua & ub) == uc) ? 1 : 0;

    // Every operand ties with the expression, so the grouping cannot surprise.
    result += a + b - c + d;

    // Parenthesised, which also produces a different result — and says so.
    result += (a + b) - (c + d);

    return result;
}

std::int32_t rank_fourteen_operands(const Cell* cells, const std::int32_t* p,
                                    std::int32_t index)
{
    std::int32_t result = 0;

    result += cells[index].value;
    result += *p;
    static_cast<void>(p);

    return result;
}

std::int32_t assignment_and_arguments(std::int32_t a, std::int32_t b, std::int32_t c)
{
    std::int32_t result = 0;

    // The assignment operator ranks 2, so *its* operands need no parentheses — the
    // standard says so in a note. That does not exempt the right operand from being
    // an expression in its own right, and there '*' ranks above '+'.
    result = (a * b) + c; //@ R302

    // A call argument is not an operand of a ranked operator at all.
    return take(a + b, c) + result;
}

std::int32_t measured(std::int32_t x, std::int32_t y)
{
    return static_cast<std::int32_t>(sizeof(x)) + y;
}
} // namespace corpus
