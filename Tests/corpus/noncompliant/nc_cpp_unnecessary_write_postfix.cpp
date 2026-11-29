/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_postfix.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1 and a postfix increment or decrement
 * whose value is used. What it yields is the value the object had, which is read and
 * observed; the value it writes is a write like any other, and when nothing reads it
 * afterwards -- the increment returned, passed to a call or used as an address as the
 * object's last use -- it is never used. A prefix increment's value is the value it
 * wrote, so returning it observes that write.
 */
#include <cstdint>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);

std::int32_t returned_after()
{
    std::int32_t count = produce(0);
    return count++; //@ R302
}

void passed_after()
{
    std::int32_t count = produce(0);
    consume(count--); //@ R302
}

void cursor_after(std::int32_t* cursor, std::int32_t value)
{
    *cursor++ = value; //@ R302
}

std::int32_t compared_after()
{
    std::int32_t count = produce(0);

    if (count++ == 0) //@ R302
    {
        consume(0);
    }

    return 0;
}

std::int32_t returned_before()
{
    std::int32_t count = produce(0);
    return ++count;
}
} // namespace corpus
