/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_expressions.cpp
* Description: Non-compliant case for R377, R378 and R379.
********************************************************************************
*/

/*
 * R377 / R378 / R379 non-compliant — MISRA C++:2023 Rules 8.18.2, 8.19.1 and
 * 8.20.1. The value of an assignment used as part of a larger expression; the
 * comma operator, which evaluates and discards its left operand where a reader
 * expects a separator; and a constant unsigned operation that wraps, which is
 * well defined and therefore never diagnosed by the compiler.
 */
#include <cstdint>
namespace corpus
{
std::int32_t chained(std::int32_t a, std::int32_t b)
{
    std::int32_t x = 0;
    std::int32_t y = 0;

    x = (y = a);                            //@ R377 R302 R302
    x = (x += b) + 1;                       //@ R377

    return x + y;
}

std::int32_t sequenced(std::int32_t a, std::int32_t b)
{
    std::int32_t result = 0;

    result = (a, b);                        //@ R378 R302

    for (std::int32_t i = 0, j = 0; i < a; ++i, ++j) //@ R378 R384 R391
    {
        result = result + j;
    }

    return result;
}

std::uint32_t wrapped()
{
    return 0U - 1U;                         //@ R379
}

} // namespace corpus