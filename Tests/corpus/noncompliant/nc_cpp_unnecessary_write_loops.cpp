/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_loops.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1 and loops. A value overwritten within
 * one pass of an infinite loop is overwritten unread like any other; a counter that is
 * only incremented is reported however the loop is left; a value written in a loop that
 * reads it on the next pass is necessary while the loop goes on, and on its last pass
 * the loop clause takes it as observed -- left by its own test, by a break, or by a goto
 * to a label outside it alike -- the write just before the goto among them -- a goto
 * being Rule 9.6.1's finding and not this rule's. A
 * loop that keeps its state for the next pass and is never left keeps it necessary.
 */
#include <cstdint>

namespace corpus
{
std::int32_t read_sensor();
std::int32_t read_other();
void consume(std::int32_t value);
bool decide();
void wait_tick();

void task_body()
{
    for (;;) //@ R384
    {
        std::int32_t sample = read_sensor();
        sample = read_other(); //@ R302
        consume(sample);
    }
}

void counted_and_left()
{
    std::int32_t retries = 0; //@ R302

    while (decide())
    {
        ++retries; //@ R302

        if (read_sensor() > 3)
        {
            break;
        }
    }

    retries = 0; //@ R302
}

std::int32_t written_before_goto(std::int32_t limit)
{
    std::int32_t state = 0;

    for (std::int32_t index = 0; index < limit; ++index)
    {
        consume(state);
        state = 3;

        if (decide())
        {
            goto done; //@ R386
        }
    }

done:
    return 0;
}

std::int32_t written_just_before_goto(std::int32_t limit)
{
    std::int32_t state = 0;

    for (std::int32_t index = 0; index < limit; ++index)
    {
        if (state > 2)
        {
            consume(state);
        }

        if (decide())
        {
            consume(index);
            continue;
        }

        state = 3;
        goto finished; //@ R386
    }

finished:
    return 0;
}

std::int32_t loop_by_goto()
{
    std::int32_t total = 0;

again:
    total = total + read_sensor();

    if (total < 10)
    {
        goto again; //@ R386 R388
    }

    return total;
}

void state_for_ever()
{
    std::uint32_t ticks = 0U;

    while (true)
    {
        ++ticks;
        wait_tick();
    }
}
} // namespace corpus
