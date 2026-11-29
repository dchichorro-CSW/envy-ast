// R313 non-compliant (C++ Rule 4.6.1): the arguments of a call are indeterminately
// sequenced, and the operands of '+' unsequenced, so a member or an object reached through a
// pointer that one of them modifies and the other reads is not ordered.
#include <cstdint>

namespace corpus
{
struct Ring
{
    std::int32_t n;
    std::int32_t buf[ 4 ];
};

std::int32_t two(std::int32_t x, std::int32_t y);
std::int32_t two(std::int32_t x, std::int32_t y)
{
    return x + y;
}

std::int32_t member_args(Ring r, Ring* pr, std::int32_t* q);
std::int32_t member_args(Ring r, Ring* pr, std::int32_t* q)
{
    std::int32_t total = two(r.n++, r.n);  //@ R313
    total += two(pr->n, pr->n++);          //@ R313
    total += r.n + r.n++;                  //@ R313
    total += two(*q, ( *q )++);            //@ R313
    return total;
}
} // namespace corpus
