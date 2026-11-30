/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unreachable.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.0.1 (R300).
********************************************************************************
*/

/*
 * R300 non-compliant — MISRA C++:2023 Rule 0.0.1. A statement that no path from
 * the function's entry block reaches.
 *
 * Assuming the program has no undefined behaviour, such a statement cannot run
 * and cannot affect anything the program produces — so its presence usually
 * means the logic is not what was intended, and a compiler that does not remove
 * it spends target memory and instruction cache on it.
 *
 * A region is reported once, at the first statement of it, which is where a
 * reader would start.
 */
#include <cstdint>

namespace corpus
{
void work();

std::int32_t after_a_return(std::int32_t given, std::int32_t& result)
{
    return result;
    result = given;                         //@ R300
}

void after_an_endless_loop(std::int32_t counter)
{
    while (true)
    {
        work();
    }

    ++counter;                              //@ R300
}

void skipped_by_a_goto(std::int32_t counter)
{
    goto LABEL;                             //@ R386
    ++counter;                              //@ R300
LABEL:
    ++counter; //@ R302
}

std::int32_t after_a_throw(std::int32_t given)
{
    throw given;
    return given;                           //@ R300
}
} // namespace corpus
