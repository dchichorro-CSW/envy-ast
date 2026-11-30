/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_vararg_include_only.cpp
* Description: Compliant case for MISRA C++:2023 Rule 21.10.1 (R460).
********************************************************************************
*/

// R460 compliant (C++ Rule 21.10.1): the C++ rule forbids the features of <cstdarg>, and its
// own example leaves the #include unmarked -- unlike C:2025's Rule 17.1, which forbids the
// directive. Including it and using nothing is not reported.
#include <cstdarg>
#include <cstdint>

namespace corpus
{
std::int32_t twice(std::int32_t v);
std::int32_t twice(std::int32_t v)
{
    return v * 2;
}
} // namespace corpus
