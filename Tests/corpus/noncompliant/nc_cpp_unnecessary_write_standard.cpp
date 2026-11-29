/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_standard.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1, the shapes the guideline's own example
 * marks, written afresh: a parameter updated and never looked at again; a parameter
 * overwritten on the first pass of a loop that is certainly entered, beside a counter
 * that is only ever incremented; a parameter overwritten before anything reads it; a
 * member written twice with nothing read between; and a value overwritten on one path and
 * abandoned on the other, reported where it is written.
 *
 * The example's first object -- a local copied from a parameter and never named again --
 * is an unused variable, Rule 0.2.1's subject, and is not reported here a second time
 * (see the group nc_cpp_unnecessary_write_unused_local). Its last example, a local handed
 * to a function that writes through a reference, needs the callee's body and is not
 * reported: the object is let go where its reference is taken.
 */
#include <cstdint>

namespace corpus
{
void consume(std::int32_t value);
char next_letter(std::int32_t from);

std::int32_t bump_and_forget(std::int32_t given)
{
    given++; //@ R302
    return 0;
}

std::int32_t first_pass(std::int32_t kept, std::int32_t bumped, std::int32_t reset)
{
    for (std::int32_t step = 0; step < 8; ++step)
    {
        reset = 7; //@ R302
        ++bumped;  //@ R302
        consume(kept);
        ++kept;
        ++reset;
    }

    return reset;
}

std::int32_t passed_value_replaced(bool choose, std::int32_t first)
{
    first = 0; //@ R302
    std::int32_t other = 4;

    if (choose)
    {
        return first;
    }

    return other;
}

struct Corner
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
    std::int32_t w;
};

std::int32_t member_twice()
{
    Corner corner{};
    corner.x = 5;
    corner.x = 6; //@ R302
    corner.z = 7;
    return corner.y;
}

char one_path_each(bool choose)
{
    char letter = next_letter(2); //@ R302

    if (choose)
    {
        letter = 'q';
        return letter;
    }

    return '\0';
}
} // namespace corpus
