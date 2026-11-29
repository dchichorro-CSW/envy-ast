/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_eval_order_sequenced.cpp
* Description: Compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

// R313 compliant (C++ Rule 4.6.1): since C++17 an assignment's right operand is sequenced
// before its left, so a member modified on the right and stored on the left is ordered --
// the forms that are undefined in C are well defined here, as the rule's own note says.
#include <cstdint>

namespace corpus
{
struct Ring
{
    std::int32_t n;
    std::int32_t m;
    std::int32_t buf[ 4 ];
};

void sequenced(Ring& r, Ring* pr);
void sequenced(Ring& r, Ring* pr)
{
    r.n = r.n++;
    r.buf[ r.n ] = r.m++;
    pr->n = pr->m + 1;
}
} // namespace corpus
