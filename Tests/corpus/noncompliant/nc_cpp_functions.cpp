/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_functions.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 8.2.10 and 9.6.5 (R368, R390).
********************************************************************************
*/

/*
 * R368 / R390 non-compliant — MISRA C++:2023 Rules 8.2.10 and 9.6.5. A function
 * that calls itself, directly and through another function, so its worst-case
 * stack cannot be established before it runs; and a function with a non-void
 * return type that falls off the end of a path, which is undefined behaviour
 * rather than a return of nothing.
 */
#include <cstdint>
namespace corpus
{
std::int32_t factorial(std::int32_t n)                        //@ R368
{
    if (n <= 1)
    {
        return 1;
    }

    return n * factorial(n - 1);
}

std::int32_t descend(std::int32_t n)                          //@ R368
{
    if (n <= 0)
    {
        return 0;
    }

    return descend(n - 1) + 1;
}

std::int32_t classify(std::int32_t value)                     //@ R390
{
    if (value > 0)
    {
        return 1;
    }
    else if (value < 0)
    {
        return -1;
    }
    else
    {
        // no return on this path
    }
}

} // namespace corpus