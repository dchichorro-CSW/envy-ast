/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_array_bound_local_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

/*
 * R372 compliant — MISRA C++:2023 Rule 8.7.1. Each index below is a local that does
 * not certainly hold its initial value where it is used, so the subscript is not
 * judged as a constant one:
 *
 *   - it is assigned, incremented, has its address taken, is bound to a reference or
 *     is captured by a lambda;
 *   - it is volatile;
 *   - a condition reads it, which is what keeps the subscript under it from running
 *     with the value it starts with -- the dead branch is not this rule's to judge;
 *   - it is a parameter, whose value is the caller's;
 *   - a condition variable of an if, a while, a for or a switch binds a reference to
 *     it or takes its address, which may write it, or reads it, which is a test.
 *
 * And an index whose constant value is inside the bound is no finding at all. The
 * condition variables were passed over until 2026-10-17, and each index below them
 * was reported with the value it starts with, though the code writes it first.
 */
#include <cstdint>

namespace corpus
{
void adjust(std::int32_t& value);

std::int32_t read_inside(std::int32_t given)
{
    std::int32_t          values[10]  = {};     //@ R399
    std::int32_t          assigned    = 12;
    std::int32_t          stepped     = 12;
    std::int32_t          addressed   = 12;
    std::int32_t          adjusted    = 12;
    std::int32_t          captured    = 12;
    volatile std::int32_t changing    = 12;     //@ R393
    std::int32_t          tested      = 12;
    std::int32_t          inside      = 9;
    std::int32_t*         where       = &addressed;

    assigned = 3; //@ R302
    ++stepped;
    adjust(adjusted);

    const auto reader = [captured]() { return captured - 10; };

    std::int32_t result = values[assigned] + values[stepped] + values[addressed] +
                          values[adjusted] + values[captured] + values[changing] +
                          values[inside] + values[given] + reader() + *where;

    if (tested < 10)
    {
        result += values[tested];
    }

    return result;
}

std::int32_t written_in_conditions()
{
    std::int32_t values[10]  = {};              //@ R399
    std::int32_t by_if       = 12;
    std::int32_t by_while    = 12;
    std::int32_t by_for      = 12;
    std::int32_t by_switch   = 12;
    std::int32_t tested      = 12;
    std::int32_t result      = 0;

    if (std::int32_t& alias = by_if)            //@ R348
    {
        alias = 3;
    }

    while (std::int32_t* const where = &by_while)
    {
        *where = 4;
        break;
    }

    for (std::int32_t pass = 0; std::int32_t& alias = by_for; ++pass) //@ R348 R384 R302 R302
    {
        alias = 0;
    }

    switch (std::int32_t& alias = by_switch)    //@ R383
    {
        default:
        {
            alias = 5;
            break;
        }
    }

    if (const std::int32_t outside = tested - 12) //@ R348
    {
        result = values[tested];
    }

    return result + values[by_if] + values[by_while] + values[by_for] + values[by_switch];
}
} // namespace corpus
