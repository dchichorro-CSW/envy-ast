/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_basic_numeric_alias.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.9.2 (R346).
********************************************************************************
*/

// R346 (C++ Rule 6.9.2) compliant: C++ lets any type alias be defined with a standard
// integer type -- its first exception says nothing of the name -- so the C-only check of
// a typedef's name does not reach a C++ unit.
#include <cstdint>

namespace corpus
{
typedef unsigned long counter_t;
using torque_t = int;
using level_t  = signed short;

std::int32_t total( counter_t counter, torque_t torque, level_t level );
std::int32_t total( counter_t counter, torque_t torque, level_t level )
{
    return static_cast< std::int32_t >( counter ) + static_cast< std::int32_t >( torque ) +
           static_cast< std::int32_t >( level );
}
} // namespace corpus
