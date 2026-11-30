/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_expressions_and_declarations.cpp
* Description: Compliant C++ case: expressions and declarations.
********************************************************************************
*/

/*
 * Compliant for the chapter 8, 11 and 12 twins, and a false-positive guard for
 * each: an assignment that is a statement in its own right rather than an
 * operand; a comma that separates arguments and declarators, which is not the
 * comma operator; a fold expression, whose comma is the fold operator and is
 * exempt by amplification; two levels of indirection, which is the limit rather
 * than a breach; an unsigned constant expression that does not wrap; an
 * enumerator list whose implicit values are all distinct; and a constexpr
 * function that recurses, which Rule 8.2.10 permits where it is evaluated
 * during translation.
 *
 * The bit-fields that used to be here moved to nc_cpp_declarations.cpp: Rule
 * 12.2.1 advises against declaring one at all, so no bit-field belongs in a
 * compliant fixture.
 */
#include <cstdint>
namespace corpus
{
enum class Colours : std::uint8_t
{
    red   = 1,
    green,
    blue,
    other = 10
};

std::int32_t deref(std::int32_t* const* value)
{
    return **value;
}

std::int32_t assign_then_use(std::int32_t a, std::int32_t b)
{
    std::int32_t x = 0;
    std::int32_t y = 0;

    x = a; //@ R302
    y = b; //@ R302
    x += y;

    return x;
}

std::int32_t separators(std::int32_t a, std::int32_t b)
{
    std::int32_t j = 0;

    for (std::int32_t i = 0; i < a; ++i)
    {
        j = j + b;
    }

    return j;
}

template <typename... Args>
void discard(Args... args)
{
    ((void)args, ...);
}

std::uint32_t does_not_wrap()
{
    return 2U - 1U;
}

constexpr std::int32_t power_of_two(std::int32_t exponent)
{
    return (exponent <= 0) ? 1 : (2 * power_of_two(exponent - 1));
}

std::int32_t use_all()
{
    static constexpr std::int32_t eight = power_of_two(3);
    return eight;
}

} // namespace corpus