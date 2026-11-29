/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_postfix.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and a postfix increment whose value is used,
 * where the value it writes is read afterwards: by the next pass of a loop that observes
 * the object -- the loop clause taking the last pass's write as observed -- by a read
 * later in the function, or by the next increment's own read in a sequence of them.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
bool more();

std::size_t filled(char* buffer, std::size_t room)
{
    std::size_t length = 0U;

    while (more() && (length < room))
    {
        buffer[length++] = 'x';
    }

    return length;
}

std::int32_t read_later()
{
    std::int32_t count = produce(0);
    std::int32_t first = count++;
    return first + count;
}

std::size_t written_in_turn(char* buffer)
{
    std::size_t length = 0U;
    buffer[length++]   = 'a';
    buffer[length++]   = 'b';
    return length;
}

std::int32_t walked(const std::int32_t* values, std::size_t count)
{
    std::int32_t total = 0;

    while (count-- > 0U)
    {
        total += *values++;
    }

    return total;
}
} // namespace corpus
