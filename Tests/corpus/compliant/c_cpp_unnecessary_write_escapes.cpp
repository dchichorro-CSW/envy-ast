/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_escapes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1, objects something this function cannot
 * see may read. Each is written as though overwritten unread, and each is let go for the
 * whole function because it leaves it: its address taken, a reference bound to it, an
 * out-parameter, a capture by reference, std::move and std::swap, a member function
 * called on it, a reference to const, an init-capture by reference. A capture by
 * reference implied by a default, and an array decaying into a call or walked by a
 * range-based for, are in nc_cpp_unnecessary_write_not_tracked.cpp beside the findings
 * of the rules they break.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
struct Counter
{
    std::int32_t count;

    std::int32_t next()
    {
        return ++count;
    }
};

std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);
void fill(std::int32_t& out);
void look(const std::int32_t& in);
void keep(std::int32_t* where);

std::int32_t address_taken()
{
    std::int32_t value = 0;
    keep(&value);
    value = 5;
    value = 6;
    return 0;
}

std::int32_t reference_bound()
{
    std::int32_t  value = 0;
    std::int32_t& alias = value;
    value = 5;
    return alias;
}

void out_parameter()
{
    std::int32_t value = 0;
    fill(value);
    value = 1;
    consume(value);
}

void const_reference()
{
    std::int32_t value = produce(1);
    look(value);
    value = 2;
    consume(value);
}

std::int32_t captured_by_reference()
{
    std::int32_t value = 0;
    auto read = [&value]() { return value; };
    value = 3;
    return read();
}

std::int32_t init_capture_by_reference()
{
    std::int32_t value = 1;
    auto read = [&held = value]() { return held; };
    value = 2;
    return read();
}

std::int32_t moved_and_swapped()
{
    std::int32_t first  = produce(1);
    std::int32_t second = std::move(first);
    first = 2;
    std::int32_t third = 3;
    std::swap(second, third);
    second = 4;
    return first + third;
}

std::int32_t member_called()
{
    Counter counter{ 0 };
    counter.count = 5;
    return counter.next();
}
} // namespace corpus
