/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_eval_order_compound.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

// R313 non-compliant (C++ Rule 4.6.1): what C++17's order for a compound assignment and for
// an overloaded operator leaves unordered. A compound assignment's own write races with a
// sibling outside it; the two operands of a '+' inside one side of an overloaded '<<' are
// ordered by nothing; and the arguments of an ordinary call are still indeterminately
// sequenced, which the rule counts as well.
#include <cstdint>

namespace corpus
{
struct Record
{
    std::int32_t n;
};

struct Sink
{
    std::int32_t sum;
};

Sink& operator<<(Sink& out, std::int32_t value);
Sink& operator<<(Sink& out, std::int32_t value)
{
    out.sum = out.sum + value;
    return out;
}

std::int32_t pair(std::int32_t a, std::int32_t b);
std::int32_t pair(std::int32_t a, std::int32_t b)
{
    return a - b;
}

std::int32_t unordered(Sink& out, Record& r, std::int32_t x);
std::int32_t unordered(Sink& out, Record& r, std::int32_t x)
{
    std::int32_t y = x;
    std::int32_t z = 0;

    z = (y += 1) + y++;              //@ R313 R377 R302
    out << (r.n + r.n++);            //@ R313
    z = z + pair(r.n++, r.n);        //@ R313

    return z + out.sum;
}
} // namespace corpus
