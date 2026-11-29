/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_invariant_while_constant.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

// R301 compliant (C++ Rule 0.0.2): the C++ rule's first exception permits a while whose
// condition is a constant expression that is true, which C:2025 does not; the narrower C
// exceptions are not applied to a C++ unit.
#include <cstdint>

namespace corpus
{
std::int32_t spin(std::int32_t n);
std::int32_t spin(std::int32_t n)
{
    std::int32_t r = 0;

    while (1U == 1U)
    {
        r += n;
        break;
    }

    return r;
}
} // namespace corpus
