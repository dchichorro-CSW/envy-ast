/*
 * R386 / R388 non-compliant: a goto used at all (Rule 9.6.1), and jumping
 * backward to a label declared earlier in the function (Rule 9.6.3).
 */
#include <cstdint>
namespace corpus
{
std::int32_t countdown(std::int32_t n)
{
    std::int32_t total = 0;

back:
    total = total + n;
    n     = n - 1;
    if (n > 0)
    {
        goto back;                          //@ R386 R388
    }

again:
    total = total + 1;
    if (total < 0)
    {
        goto again;                         //@ R386 R388
    }

once_more:
    total = total + 2;
    if (total < -1)
    {
        goto once_more;                     //@ R386 R388
    }

    return total;
}

} // namespace corpus