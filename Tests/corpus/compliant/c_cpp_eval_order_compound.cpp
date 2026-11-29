/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_eval_order_compound.cpp
* Description: Compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

// R313 compliant (C++ Rule 4.6.1): forms C++17 sequences that C leaves unsequenced. A
// compound assignment orders its right operand before its left, as '=' does, and an
// overloaded operator orders its operands as the built-in one it stands for, so a stream's
// '<<' is as well defined as the shift. Each was reported until 2026-10-17: a compound
// assignment is a node of its own and an overloaded operator is a call, and neither reached
// the code that knows C++17's order -- first for a variable, and once the object could be a
// member or a dereference, for those too.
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

Sink& operator+=(Sink& out, std::int32_t value);
Sink& operator+=(Sink& out, std::int32_t value)
{
    out.sum = out.sum + value;
    return out;
}

std::int32_t variables(Sink& out, std::int32_t x, std::int32_t i);
std::int32_t variables(Sink& out, std::int32_t x, std::int32_t i)
{
    std::int32_t y = x;
    std::int32_t k = i;

    y += y++;
    out << k << k++;
    out += k++;

    return y + out.sum;
}

std::int32_t members(Sink& out, Record& r, std::int32_t* q);
std::int32_t members(Sink& out, Record& r, std::int32_t* q)
{
    r.n += r.n++;
    out << r.n << r.n++;
    *q += ( *q )++;

    return r.n + *q;
}
} // namespace corpus
