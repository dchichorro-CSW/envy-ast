/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_goto_into_block.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 9.6.1 and 9.6.2 (R386, R387).
********************************************************************************
*/

/*
 * R386 / R387 non-compliant: a goto used at all (Rule 9.6.1), and jumping
 * forward *into* a nested block rather than to a label in a surrounding one
 * (Rule 9.6.2). Each jump enters no variable's scope, so the code is well-formed
 * C++ — which is the point: the language permits it and the guideline does not.
 */
#include <cstdint>
namespace corpus
{
std::int32_t step(std::int32_t n)
{
    std::int32_t total = 0;

    goto inner_one;                         //@ R386 R387
    if (n > 0)                              //@ R300
    {
    inner_one:
        total = total + 1;
    }

    goto inner_two;                         //@ R386 R387
    while (n > 1)
    {
    inner_two:
        total = total + 2;
        n     = n - 1;
    }

    goto inner_three;                       //@ R386 R387
    {
    inner_three:
        total = total + 3;
    }

    return total;
}

} // namespace corpus