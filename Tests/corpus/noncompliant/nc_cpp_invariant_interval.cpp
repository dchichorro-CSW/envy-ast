/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_invariant_interval.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

// R301 non-compliant (C++ Rule 0.0.2): comparisons of one object with constants that settle
// the answer between them.
#include <cstdint>

namespace corpus
{
std::int32_t classify(std::int8_t level, std::int32_t x);
std::int32_t classify(std::int8_t level, std::int32_t x)
{
    std::int32_t r = 0;

    if ((level < 3) && (level > 7))    //@ R301
    {
        r = 1;                         //@ R300
    }
    if ((level < 7) || (level > 3))    //@ R301
    {
        r = 2;
    }
    if ((x == 1) && (x == 2))          //@ R301
    {
        r = 3;                         //@ R300
    }

    return r;
}
} // namespace corpus
