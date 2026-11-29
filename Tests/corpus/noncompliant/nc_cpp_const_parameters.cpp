/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_parameters.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant — MISRA C++:2023 Rule 10.1.1. The target of a pointer or
 * reference parameter should be const-qualified where the function does not
 * change it.
 *
 * The qualifier is a statement in the interface rather than a note in the body: a
 * caller reading the declaration learns whether their object can come back
 * altered, and the compiler enforces the answer. Leaving it off says the object
 * may be written when it will not be, which is the least useful thing a signature
 * can say.
 */
#include <cstdint>

namespace corpus
{
struct Reading
{
    std::int32_t first;
    std::int32_t second;
};

std::int32_t sum_through_a_reference(Reading& taken)        //@ R392
{
    return taken.first + taken.second;
}

std::int32_t sum_through_a_pointer(Reading* taken)          //@ R392
{
    return taken->first + taken->second;
}

// Both parameters are only read, so both want the qualifier.
std::int32_t compare(Reading& left, Reading& right)         //@ R392 R392
{
    return (left.first < right.first) ? -1 : 1;
}
} // namespace corpus
