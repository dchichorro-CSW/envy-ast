/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ext_omitted_middle.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 4.1.1 (R310).
********************************************************************************
*/

// R310 (C++ Rule 4.1.1) non-compliant: the conditional operator with its middle
// operand left out is an extension in C++ as in C, and the twin of Dir 1.2 reports it at
// the '?'. Its first operand is still converted to bool, which Rule 7.0.2 (R348) reports
// for an int and for a pointer; R436 is Rule 19.0.2, a function-like macro.
#include <cstdint>

#define OR_DEFAULT( x ) ( ( x ) ?: 7 )            //@ R310 R436

namespace corpus
{
std::int32_t pick( std::int32_t a, const std::int32_t* p, const std::int32_t* q );
std::int32_t pick( std::int32_t a, const std::int32_t* p, const std::int32_t* q )
{
    const std::int32_t  value  = a ?: 5;          //@ R310 R348
    const std::int32_t* chosen = p ?: q;          //@ R310 R348

    return value + *chosen + OR_DEFAULT( a );     //@ R348
}
} // namespace corpus
